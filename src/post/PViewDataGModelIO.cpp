// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include "GmshConfig.h"
#include "GmshMessage.h"
#include "PViewDataGModel.h"
#include "PViewDataList.h"
#include "MVertex.h"
#include "MElement.h"

// the number of components of element node data, from the number of values
// given for each element and its number of nodes; -1 if they do not agree
template <class F>
static int elementNodeDataComponents(GModel *model,
                                     const std::vector<std::size_t> &tags,
                                     F numValues)
{
  int numComp = -1;
  for(std::size_t i = 0; i < tags.size(); i++) {
    MElement *e = model->getMeshElementByTag(tags[i]);
    if(!e) {
      Msg::Error("Unknown element %zu in element node data", tags[i]);
      return -1;
    }
    std::size_t n = e->getNumVertices(), v = numValues(i);
    int c = (n && v % n == 0) ? (int)(v / n) : -1;
    if(c < 1 || (numComp > 0 && c != numComp)) {
      Msg::Error("Cannot infer the number of components of element node data "
                 "(%zu values for element %zu with %zu nodes): give it",
                 v, tags[i], n);
      return -1;
    }
    numComp = c;
  }
  return numComp;
}

bool PViewDataGModel::addData(GModel *model,
                              const std::map<int, std::vector<double> > &data,
                              int step, double time, int partition, int numComp)
{
  if(data.empty()) return false;
  if(step < 0) return false;
  changed();

  if(numComp < 0) {
    numComp = 9;
    for(auto it = data.begin(); it != data.end(); it++)
      numComp = std::min(numComp, (int)it->second.size());
  }

  if(!_getStep(step, model, numComp)) return false;
  _steps[step]->setTime(time);

  // (indexed by tag)
  _steps[step]->resizeData((_type == NodeData) ?
                             model->getMaxVertexNumber() + 1 :
                             model->getMaxElementNumber() + 1);

  for(auto it = data.begin(); it != data.end(); it++) {
    int mult = it->second.size() / numComp;
    double *d = _steps[step]->getData(it->first, true, mult);
    for(int j = 0; j < numComp * mult; j++) d[j] = it->second[j];
  }
  if(partition >= 0) _steps[step]->getPartitions().insert(partition);
  _finalizeStep(step);
  return true;
}

bool PViewDataGModel::addData(GModel *model,
                              const std::vector<std::size_t> &tags,
                              const std::vector<std::vector<double>> &data,
                              int step, double time, int partition, int numComp,
                              bool minMax)
{
  if(data.empty() || tags.empty() || data.size() != tags.size()) return false;
  changed();

  if(numComp < 0) {
    if(_type == ElementNodeData) {
      numComp = elementNodeDataComponents(
        model, tags, [&](std::size_t i) { return data[i].size(); });
      if(numComp < 0) return false;
    }
    else {
      numComp = 9;
      for(std::size_t i = 0; i < data.size(); i++)
        numComp = std::min(numComp, (int)data[i].size());
    }
  }

  if(!_getStep(step, model, numComp)) return false;
  _steps[step]->setTime(time);

  // (indexed by tag)
  _steps[step]->resizeData((_type == NodeData) ?
                             model->getMaxVertexNumber() + 1 :
                             model->getMaxElementNumber() + 1);

  for(std::size_t i = 0; i < data.size(); i++) {
    int mult = data[i].size() / numComp;
    double *d = _steps[step]->getData(tags[i], true, mult);
    for(int j = 0; j < numComp * mult; j++) d[j] = data[i][j];
  }
  if(partition >= 0) _steps[step]->getPartitions().insert(partition);
  _finalizeStep(step, minMax);
  return true;
}

bool PViewDataGModel::addData(GModel *model,
                              const std::vector<std::size_t> &tags,
                              const std::vector<double> &data, int step,
                              double time, int partition, int numComp)
{
  if(data.empty() || tags.empty()) return false;
  changed();

  std::size_t stride = data.size() / tags.size();
  if(stride < 1) return false;
  if(data.size() % tags.size()) {
    // (e.g. node values of polygons with different numbers of nodes)
    Msg::Error("Homogeneous data needs the same number of values for all "
               "the entities (%zu values for %zu entities)", data.size(),
               tags.size());
    return false;
  }

  if(numComp < 0) {
    if(_type == ElementNodeData) {
      numComp = elementNodeDataComponents(
        model, tags, [&](std::size_t) { return stride; });
      if(numComp < 0) return false;
    }
    else {
      numComp = (int)stride;
    }
  }

  if(numComp < 1 || stride % numComp) {
    Msg::Error("%zu values per entity are not a multiple of %d components",
               stride, numComp);
    return false;
  }

  if(!_getStep(step, model, numComp)) return false;
  _steps[step]->setTime(time);

  // (indexed by tag)
  _steps[step]->resizeData((_type == NodeData) ?
                             model->getMaxVertexNumber() + 1 :
                             model->getMaxElementNumber() + 1);

  int mult = stride / numComp;
  for(std::size_t i = 0; i < tags.size(); i++) {
    double *d = _steps[step]->getData(tags[i], true, mult);
    int k = i * stride;
    for(std::size_t j = 0; j < stride; j++) d[j] = data[k + j];
  }
  if(partition >= 0) _steps[step]->getPartitions().insert(partition);
  _finalizeStep(step);
  return true;
}

void PViewDataGModel::destroyData()
{
  for(std::size_t i = 0; i < _steps.size(); i++) _steps[i]->destroyData();
}

// the lists (in the order of PViewDataList::getListPointers()) hold, for each
// element, its tag and then its values at each step
void PViewDataGModel::importLists(int N[24], std::vector<double> *V[24])
{
  for(int i = 0; i < 24; i++) {
    if(!N[i]) continue;
    std::vector<double> &list = *V[i];
    int nc = PViewDataList::listKinds[i].numComp;
    int nn = PViewDataList::listKinds[i].numNodes;
    int stride = list.size() / N[i];
    int numSteps = (stride - 1) / nc / nn;
    for(int step = 0; step < numSteps; step++) {
      if(!_getStep(step, GModel::current(), nc)) break;
      _steps[step]->setTime(step);
      for(std::size_t j = 0; j < list.size(); j += stride) {
        double *d = _steps[step]->getData((int)list[j], true, nn);
        for(int k = 0; k < nc * nn; k++)
          d[k] = list[j + 1 + nc * nn * step + k];
      }
    }
  }
  finalize();
}

void PViewDataGModel::sendToServer(const std::string &name)
{
  if(_steps.empty()) return;

  if(_type != NodeData) {
    Msg::Error("sendToServer currently only implemented for nodal datasets");
    return;
  }

  int numEnt = 0, numComp = 0;
  for(std::size_t step = 0; step < _steps.size(); step++) {
    int nc = _steps[step]->getNumComponents();
    int ne = 0;
    for(std::size_t i = 0; i < _steps[step]->getNumData(); i++)
      if(_steps[step]->getData(i)) ne++;
    if(!step) {
      numEnt = ne;
      numComp = nc;
    }
    else {
      if(ne != numEnt || nc != numComp) {
        Msg::Error("Can not send heterogeneous view to server");
        return;
      }
    }
  }

  std::vector<double> exp;
  exp.push_back(numEnt);

  for(std::size_t i = 0; i < _steps[0]->getNumData(); i++) {
    if(_steps[0]->getData(i)) {
      MVertex *v = _steps[0]->getModel()->getMeshVertexByTag(i);
      if(!v) {
        Msg::Error("Unknown node %zu in data", i);
        return;
      }
      int num = v->getNum();
      exp.push_back(num);
      for(std::size_t step = 0; step < _steps.size(); step++) {
        for(int k = 0; k < numComp; k++) {
          double data = _steps[step]->getData(i)[k];
          exp.push_back(data);
        }
      }
    }
  }

  Msg::SetOnelabNumber(name, exp, false);
}
