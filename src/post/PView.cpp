// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <string.h>
#include <algorithm>
#include "PView.h"
#include "PViewDataList.h"
#include "PViewDataGModel.h"
#include "PViewOptions.h"
#include "VertexArray.h"
#include "SmoothData.h"
#include "adaptiveData.h"
#include "GmshMessage.h"
#include "GmshConfig.h"
#include "OwnerCache.h"
#include "Context.h"
#include "ClipPlanes.h"
#include "Options.h"

int PView::_globalTag = 1;
std::vector<PView *> PView::list;

void PView::_init(int tag)
{
  if(tag >= 0) {
    if(tag == 0)
      Msg::Warning("Using tag == 0 in view is discouraged; view tags should be >= 1");
    _tag = tag;
    _globalTag = std::max(_globalTag, _tag) + 1;
  }
  else {
    _tag = _globalTag++;
  }

  _changed = true;
  _aliasOf = -1;
  _eye = SPoint3(0., 0., 0.);
  va_points = va_lines = va_outlines = va_triangles = va_vectors = va_ellipses =
    nullptr;
  va_clip_lines = va_clip_outlines = va_clip_triangles = nullptr;
  normals = nullptr;
  _clipAdaptive = nullptr;
  _clipLayer = nullptr;

  for(std::size_t i = 0; i < list.size(); i++) {
    if(list[i]->getTag() == _tag) {
      // in normal operation this should not happen, but we allow it when
      // programmatically forcing view tags (e.g. when using the views from
      // within getdp's post-processing operations); this is dangerous, as it
      // breaks aliases
      Msg::Info("Removing existing View[%d] (tag = %d)", i, _tag);
      delete list[i]; // warning: this changes the list
    }
  }

  list.push_back(this);
  for(std::size_t i = 0; i < list.size(); i++) list[i]->setIndex(i);
}

PView::PView(int tag)
{
  _init(tag);
  _data = new PViewDataList();
  _options = new PViewOptions(*PViewOptions::reference());
}

PView::PView(PViewData *data, int tag)
{
  _init(tag);
  _data = data;
  _options = new PViewOptions(*PViewOptions::reference());
}

PView::PView(PView *ref, bool copyOptions, int tag)
{
  _init(tag);

  if(ref->getAliasOf() >= 0) { // alias of an alias
    PView *orig = getViewByTag(ref->getAliasOf());
    if(orig)
      _aliasOf = orig->getTag();
    else {
      Msg::Warning("Original view for alias does not exist anymore");
      _aliasOf = ref->getTag();
    }
  }
  else
    _aliasOf = ref->getTag();

  _data = ref->getData();
  if(copyOptions)
    _options = new PViewOptions(*ref->getOptions());
  else
    _options = new PViewOptions(*PViewOptions::reference());
}

PView::PView(const std::string &xname, const std::string &yname,
             std::vector<double> &x, std::vector<double> &y)
{
  _init();
  _data = new PViewDataList();
  _data->setXY(x, y);
  _data->setName(yname);
  _data->setFileName(yname + ".pos");
  _options = new PViewOptions(*PViewOptions::reference());
  _options->type = PViewOptions::Plot2D;
  _options->axes = 3;
  _options->lineWidth = 2.;
  _options->pointSize = 4.;
  _options->axesLabel[0] = xname;
}

void PView::addStep(std::vector<double> &y)
{
  PViewDataList *d = dynamic_cast<PViewDataList *>(_data);
  if(d)
    d->addStep(y);
  else
    Msg::Error("Can only add step data to list-based datasets");
}

PView::PView(const std::string &name, std::vector<double> &x,
             std::vector<double> &y, std::vector<double> &z,
             std::vector<double> &v)
{
  _init();
  _data = new PViewDataList();
  _data->setXYZV(x, y, z, v);
  _data->setName(name);
  _data->setFileName(name + ".pos");
  _options = new PViewOptions(*PViewOptions::reference());
  _options->axes = 3;
  _options->pointSize = 7.;
  _options->pointType = 1.;
}

PView::PView(const std::string &name, const std::string &type, GModel *model,
             std::map<int, std::vector<double> > &data, double time,
             int numComp, int tag)
{
  _init(tag);
  PViewDataGModel::DataType t;
  if(type == "NodeData")
    t = PViewDataGModel::NodeData;
  else if(type == "ElementData")
    t = PViewDataGModel::ElementData;
  else if(type == "ElementNodeData")
    t = PViewDataGModel::ElementNodeData;
  else if(type == "Beam")
    t = PViewDataGModel::BeamData;
  else {
    Msg::Error("Unknown type of view to create '%s'", type.c_str());
    return;
  }
  PViewDataGModel *d = new PViewDataGModel(t);
  d->addData(model, data, 0, time, 1, numComp);
  d->setName(name);
  d->setFileName(name + ".msh");
  _data = d;
  _options = new PViewOptions(*PViewOptions::reference());
}

void PView::addStep(GModel *model,
                    const std::map<int, std::vector<double> > &data,
                    double time, int numComp)
{
  PViewDataGModel *d = dynamic_cast<PViewDataGModel *>(_data);
  if(d)
    d->addData(model, data, d->getNumTimeSteps(), time, 1, numComp);
  else
    Msg::Error("Can only add step data to mesh-based datasets");
}

PView::~PView()
{
  deleteVertexArrays();
  _deleteClipAdaptive();
  // what the drawing keeps for this view (its glyphs, its clip token) goes
  // with it
  OwnerCacheBase::release(this);
  if(normals) delete normals;
  if(_options) delete _options;

  auto it = std::find(list.begin(), list.end(), this);
  if(it != list.end()) list.erase(it);
  for(std::size_t i = 0; i < list.size(); i++) list[i]->setIndex(i);

  if(!_data) return;

  // do not delete if another view is an alias of this one
  for(std::size_t i = 0; i < list.size(); i++)
    if(list[i]->getAliasOf() == _tag) return;

  // do not delete if this view is an alias and 1) if the original
  // still exists, or 2) if there are other aliases to the same view
  if(_aliasOf >= 0)
    for(std::size_t i = 0; i < list.size(); i++)
      if(list[i]->getTag() == _aliasOf || list[i]->getAliasOf() == _aliasOf)
        return;

  Msg::Debug("Deleting data in View[%d] (tag = %d)", _index, _tag);
  delete _data;
}

int PView::getGlobalTag() { return _globalTag; }

void PView::setGlobalTag(int tag) { _globalTag = tag; }

void PView::deleteClipVertexArrays()
{
  if(va_clip_lines) delete va_clip_lines;
  va_clip_lines = nullptr;
  if(va_clip_outlines) delete va_clip_outlines;
  va_clip_outlines = nullptr;
  if(va_clip_triangles) delete va_clip_triangles;
  va_clip_triangles = nullptr;
}

void PView::deleteVertexArrays()
{
  if(va_points) delete va_points;
  va_points = nullptr;
  if(va_lines) delete va_lines;
  va_lines = nullptr;
  if(va_outlines) delete va_outlines;
  va_outlines = nullptr;
  if(va_triangles) delete va_triangles;
  va_triangles = nullptr;
  if(va_vectors) delete va_vectors;
  va_vectors = nullptr;
  if(va_ellipses) delete va_ellipses;
  va_ellipses = nullptr;
  deleteClipVertexArrays();
  // as above: the arrays of the planes are only filled again when what they
  // were filled for has changed
  invalidateClipVertexArrays();
}

void PView::setOptions(PViewOptions *val)
{
  // deep copy options
  if(val)
    *_options = *val;
  else if(_options)
    *_options = *PViewOptions::reference();
}

PViewData *PView::getData(bool useAdaptiveIfAvailable)
{
  if(useAdaptiveIfAvailable && _clipLayer) return _clipLayer;
  // (the adaptive data refining a view to save it has no data of its own)
  if(useAdaptiveIfAvailable && _data->getAdaptiveData() && !_data->isRemote() &&
     _data->getAdaptiveData()->getData())
    return _data->getAdaptiveData()->getData();
  return _data;
}

void PView::getAdaptiveRange(double &min, double &max)
{
  min = 0.;
  max = -1.;
  // (an empty custom range is the range of the values: none)
  if(_options->rangeType == PViewOptions::Custom &&
     _options->customMin != _options->customMax) {
    min = _options->customMin;
    max = _options->customMax;
  }
}

void PView::_deleteClipAdaptive()
{
  if(_clipAdaptive) delete _clipAdaptive;
  _clipAdaptive = nullptr;
  _clipLayer = nullptr;
}

// the elements the clipping planes of a view cut
class planesSelection : public adaptiveSelection {
private:
  int _mask;
  activePlanes _planes;
  lowerDims _others;

public:
  planesSelection(int mask, lowerDims others = allRefined)
    : _mask(mask), _planes(mask), _others(others)
  {
  }
  lowerDims others() const override { return _others; }
  bool mayKeep(const float *sphere) const override
  {
    return _planes.gap(sphere) <= 0.;
  }
  bool keeps(int n, const double *x, const double *y,
             const double *z) const override
  {
    // (as the clipping code tells them)
    return clipPlanes::cuts(_mask, n, [&](int j, int k) {
      return k == 0 ? x[j] : k == 1 ? y[j] : z[j];
    });
  }
  std::vector<double> key() const override
  { return CTX::instance()->clipKey(_mask); }
};

adaptiveData *PView::initAdaptiveData()
{
  if(!_options->adaptVisualizationGrid || _data->isRemote()) return nullptr;
  if(_data->getAdaptiveData() && _data->getAdaptiveData()->isOutdated())
    _data->destroyAdaptiveData();
  _data->initAdaptiveData();
  return _data->getAdaptiveData();
}

void PView::adapt(bool whole)
{
  if(!initAdaptiveData()) return;
  double min, max;
  getAdaptiveRange(min, max);
  bool skin = !whole && _options->adaptsSkinOnly();
  // Where the clipping planes cut, what is drawn is refined apart (see
  // refineClipLayer()); where they only leave the cut elements, these are
  // what is refined. Not if the options move the nodes, which the planes are
  // compared with: everything is then refined.
  CTX *ctx = CTX::instance();
  bool clipped = skin && _options->clip && activePlanes(_options->clip).num();
  bool cutOnly = clipped && ctx->clipWholeElements &&
                 ctx->clipOnlyDrawIntersectingVolume;
  bool apart = clipped && (ctx->clipCapping || ctx->clipWholeElements);
  if((cutOnly || apart) && _options->movesNodes()) skin = false;
  planesSelection cut(_options->clip);
  bool select = cutOnly && skin;
  _data->getAdaptiveData()->setPartitionsTogether(_options->drawSkinOnly == 2 ||
                                                  _options->adaptSkinOnly == 2);
  _data->getAdaptiveData()->changeResolution(
    _options->timeStep, _options->maxRecursionLevel, _options->targetError,
    nullptr, min, max, skin && !select, select ? &cut : nullptr);
}

void PView::useClipLayer(bool use)
{
  _clipLayer = (use && _clipAdaptive) ? _clipAdaptive->getData() : nullptr;
}

bool PView::refineClipLayer()
{
  adaptiveData *a = _data->getAdaptiveData();
  if(!a || !a->isSkinOnly()) {
    _deleteClipAdaptive();
    return false;
  }
  if(_clipAdaptive && _clipAdaptive->isOutdated()) _deleteClipAdaptive();
  if(!_clipAdaptive) _clipAdaptive = new adaptiveData(_data);
  _clipAdaptive->copySkinOf(*a);
  double min, max;
  getAdaptiveRange(min, max);
  // (the curves and surfaces the clip arrays take from it: none for the caps,
  // the cut ones for the whole elements, or all if the planes only cut the
  // volumes; see fillClipVertexArrays())
  CTX *ctx = CTX::instance();
  planesSelection cut(_options->clip,
                      !ctx->clipWholeElements ? adaptiveSelection::noneRefined :
                      ctx->clipOnlyVolume     ? adaptiveSelection::allRefined :
                                                adaptiveSelection::selected);
  _clipAdaptive->changeResolution(_options->timeStep,
                                  _options->maxRecursionLevel,
                                  _options->targetError, nullptr, min, max,
                                  false, &cut);
  return true;
}

void PView::widenAdaptedRange(double &min, double &max)
{
  adaptiveData *a = _data->getAdaptiveData();
  if(!a || !a->isPartial()) return;
  min = std::min(min, _data->getMin(_options->timeStep));
  max = std::max(max, _data->getMax(_options->timeStep));
}

void PView::adaptWhole()
{
  adaptiveData *a = _data->getAdaptiveData();
  if(a && a->isPartial()) adapt(true);
}

bool PView::savesAdapted()
{
  return CTX::instance()->post.saveAdapted && !_data->isRemote() &&
         _data->haveHighOrderInterpolation();
}

// the steps refined to be saved (apart from what the view draws), and the
// data given adaptive data for it
static std::vector<adaptiveData *> refinedToSave;
static std::vector<PViewData *> madeAdaptiveToSave;

std::vector<PViewDataList *> PView::getAdaptedSteps()
{
  // (model-based data gives all the nodes of its elements, which refining
  // needs, only if it has adaptive data)
  if(!_data->getAdaptiveData()) {
    _data->initAdaptiveDataLight(0, 0, 0.);
    madeAdaptiveToSave.push_back(_data);
  }
  std::vector<PViewDataList *> steps(_data->getNumTimeSteps(), nullptr);
  for(std::size_t step = 0; step < steps.size(); step++) {
    if(!_data->hasTimeStep(step)) continue;
    adaptiveData *a = new adaptiveData(_data);
    refinedToSave.push_back(a);
    double min, max;
    getAdaptiveRange(min, max);
    a->changeResolution(step, _options->maxRecursionLevel,
                        _options->targetError, nullptr, min, max);
    PViewDataList *l = static_cast<PViewDataList *>(a->getData());
    l->setName(_data->getName());
    l->setTimes({_data->getTime(step)});
    l->setFirstStep(step);
    steps[step] = l;
  }
  return steps;
}

bool PView::savesSeveralMeshes()
{
  if(!savesAdapted()) return _data->hasMultipleMeshes();
  int numSteps = 0;
  for(int step = 0; step < _data->getNumTimeSteps(); step++)
    if(_data->hasTimeStep(step)) numSteps++;
  return numSteps > 1;
}

void PView::doneSaving()
{
  for(auto a : refinedToSave) delete a;
  refinedToSave.clear();
  for(auto d : madeAdaptiveToSave) d->destroyAdaptiveData();
  madeAdaptiveToSave.clear();
}

void PView::setChanged(bool val)
{
  _changed = val;
  // reset the eye position everytime we change the view so that the
  // arrays get resorted for transparency
  if(_changed) _eye = SPoint3(0., 0., 0.);
  // the views that draw this one as their data source, or raise by it, show
  // its options
  if(_changed) {
    for(PView *v : list) {
      if(v == this || v->_changed) continue;
      PViewOptions *o = v->getOptions();
      if(o && (o->externalViewIndex == _index ||
               (o->useGenRaise && o->viewIndexForGenRaise == _index)))
        v->setChanged(true);
    }
  }
}

void PView::animate(bool time, int incr)
{
  static int inCycle = -1;
  if(time) {
    for(std::size_t i = 0; i < list.size(); i++) {
      if(opt_view_visible(i, GMSH_GET, 0)) {
        // skip empty steps
        int step = (int)opt_view_timestep(i, GMSH_GET, 0) + incr;
        int numSteps = (int)opt_view_nb_timestep(i, GMSH_GET, 0);
        for(int j = 0; j < numSteps; j++) {
          if(list[i]->getData()->hasTimeStep(step))
            break;
          else
            step += incr;
          if(step < 0) step = numSteps - 1;
          if(step > numSteps - 1) step = 0;
        }
        opt_view_timestep(i, GMSH_SET | GMSH_GUI, step);
      }
    }
    return;
  }
  // hide all views except the one in the cycle
  int n = (int)list.size();
  if(incr == 0)
    inCycle = 0;
  else if(incr > 0) {
    if((inCycle += incr) >= n) inCycle = 0;
  }
  else {
    if((inCycle += incr) < 0) inCycle = n - 1;
  }
  if(incr >= 0) {
    for(int i = 0; i < n; i++)
      opt_view_visible(i, GMSH_SET | GMSH_GUI, (i == inCycle));
  }
  else {
    for(int i = n - 1; i >= 0; i--)
      opt_view_visible(i, GMSH_SET | GMSH_GUI, (i == inCycle));
  }
}

void PView::combine(bool time, int how, bool remove, bool copyOptions)
{
  // time == true: combine the timesteps (otherwise combine the elements)
  // how == 0: try to combine all visible views
  //        1: try to combine all views
  //        2: try to combine all views having identical names

  std::vector<nameData> nds;
  for(std::size_t i = 0; i < list.size(); i++) {
    PView *p = list[i];
    PViewData *data = p->getData();
    if(how || p->getOptions()->visible) {
      nameData nd;
      // this will lead to weird results if there are views named
      // "__all__" or "__vis__" :-)
      if(how == 2)
        nd.name = data->getName();
      else if(how == 1)
        nd.name = "__all__";
      else
        nd.name = "__vis__";
      std::size_t j = 0;
      while(j < nds.size()) {
        if(nds[j].name == nd.name) {
          nds[j].data.push_back(data);
          nds[j].indices.push_back(i);
          break;
        }
        j++;
      }
      if(j == nds.size()) {
        nd.data.push_back(data);
        nd.indices.push_back(i);
        nd.options = p->getOptions();
        nds.push_back(nd);
      }
    }
  }

  std::set<PView *> rm;
  for(std::size_t i = 0; i < nds.size(); i++) {
    if(nds[i].data.size() > 1) { // there's potentially something to combine
      // sanity checks:
      bool allListBased = true, allModelBased = true;
      for(std::size_t j = 0; j < nds[i].data.size(); j++) {
        PViewDataList *d1 = dynamic_cast<PViewDataList *>(nds[i].data[j]);
        if(!d1) allListBased = false;
        PViewDataGModel *d2 = dynamic_cast<PViewDataGModel *>(nds[i].data[j]);
        if(!d2) allModelBased = false;
      }
      PViewData *data = nullptr;
      if(allListBased) { data = new PViewDataList(); }
      else if(allModelBased) {
        PViewDataGModel *d2 = dynamic_cast<PViewDataGModel *>(nds[i].data[0]);
        data = new PViewDataGModel(d2->getType());
      }
      else {
        Msg::Error("Cannot combine hybrid list/mesh-based datasets");
        continue;
      }
      PView *p = new PView(data);
      bool res = time ? data->combineTime(nds[i]) : data->combineSpace(nds[i]);
      if(res) {
        for(std::size_t j = 0; j < nds[i].indices.size(); j++)
          rm.insert(list[nds[i].indices[j]]);
        if(copyOptions && nds[i].options) p->setOptions(nds[i].options);
      }
      else
        delete p;
    }
  }
  if(remove)
    for(auto it = rm.begin(); it != rm.end(); it++) delete *it;
}

class PViewLessThanName {
public:
  bool operator()(PView *v1, PView *v2) const
  {
    return v1->getData()->getName() < v2->getData()->getName();
  }
};

void PView::sortByName()
{
  std::sort(list.begin(), list.end(), PViewLessThanName());
  for(std::size_t i = 0; i < list.size(); i++) list[i]->setIndex(i);
}

PView *PView::getViewByName(const std::string &name, int timeStep,
                            int partition, const std::string &fileName)
{
  // search views from most recently to least recently added
  for(int i = list.size() - 1; i >= 0; i--) {
    if(list[i]->getData()->getName() == name &&
       ((timeStep < 0 || !list[i]->getData()->hasTimeStep(timeStep)) ||
        (partition < 0 ||
         !list[i]->getData()->hasPartition(timeStep, partition))) &&
       (fileName.empty() || !list[i]->getData()->hasFileName(fileName)))
      return list[i];
  }
  return nullptr;
}

int PView::getListIndex(int i)
{
  const int n = (int)list.size();
  if(i < 0) i += n;
  return (i >= 0 && i < n) ? i : -1;
}

PView *PView::getViewByFileName(const std::string &fileName, int timeStep,
                                int partition)
{
  // search views from most recently to least recently added
  for(int i = list.size() - 1; i >= 0; i--) {
    if(list[i]->getData()->getFileName() == fileName &&
       ((timeStep < 0 || !list[i]->getData()->hasTimeStep(timeStep)) ||
        (partition < 0 ||
         !list[i]->getData()->hasPartition(timeStep, partition))))
      return list[i];
  }
  return nullptr;
}

PView *PView::getViewByTag(int tag, int timeStep, int partition)
{
  for(std::size_t i = 0; i < list.size(); i++) {
    if(list[i]->getTag() == tag &&
       ((timeStep < 0 || !list[i]->getData()->hasTimeStep(timeStep)) ||
        (partition < 0 ||
         !list[i]->getData()->hasPartition(timeStep, partition))))
      return list[i];
  }
  return nullptr;
}

double PView::getMemoryInMB()
{
  double mem = 0;
  if(va_points) mem += va_points->getMemoryInMB();
  if(va_lines) mem += va_lines->getMemoryInMB();
  if(va_outlines) mem += va_outlines->getMemoryInMB();
  if(va_triangles) mem += va_triangles->getMemoryInMB();
  if(va_vectors) mem += va_vectors->getMemoryInMB();
  if(va_ellipses) mem += va_ellipses->getMemoryInMB();
  mem += getData()->getMemoryInMB();
  return mem;
}
