// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include "BasisFactory.h"
#include "GmshDefines.h"
#include "polynomialBasis.h"
#include "pyramidalBasis.h"
#include "bezierBasis.h"
#include "miniBasis.h"
#include "CondNumBasis.h"
#include "JacobianBasis.h"
#include <map>
#include <atomic>
#include <cstddef>

std::map<int, nodalBasis *> BasisFactory::fs;

// Lock-free copy of fs indexed by the MSH element type, so that the nodal
// basis of an element can be fetched concurrently by many threads (e.g. by
// MElement::getJacobian or MElement::xyz2uvw called from an OpenMP loop),
// while fs itself is only read and written in the critical section below
static std::atomic<nodalBasis *> fsByTag[MSH_MAX_NUM + 1];
std::map<FuncSpaceData, bezierBasis *> BasisFactory::bs;
std::map<std::pair<int, int>, CondNumBasis *> BasisFactory::cs;
std::map<std::pair<int, FuncSpaceData>, JacobianBasis *> BasisFactory::js;
std::map<std::pair<int, FuncSpaceData>, GradientBasis *> BasisFactory::gs;

const nodalBasis *BasisFactory::getNodalBasis(int tag)
{
  // If the Basis has already been built, return it.
  const bool fast = tag >= 0 && tag <= MSH_MAX_NUM;
  if(fast) {
    nodalBasis *b = fsByTag[tag].load(std::memory_order_acquire);
    if(b) return b;
  }
  nodalBasis *existing = nullptr;
#pragma omp critical(getNodalBasis)
  {
    auto it = fs.find(tag);
    if(it != fs.end()) existing = it->second;
  }
  if(existing) return existing;

  // Get the parent type to see which kind of basis we want to create
  nodalBasis *F = nullptr;
  if(tag == MSH_TRI_MINI)
    F = new miniBasisTri();
  else if(tag == MSH_TET_MINI)
    F = new miniBasisTet();
  else {
    int parentType = ElementType::getParentType(tag);
    switch(parentType) {
    case(TYPE_PNT):
    case(TYPE_LIN):
    case(TYPE_TRI):
    case(TYPE_QUA):
    case(TYPE_PRI):
    case(TYPE_TET):
    case(TYPE_HEX): F = new polynomialBasis(tag); break;
    case(TYPE_PYR): F = new pyramidalBasis(tag); break;
    case(TYPE_POLYG):
    case(TYPE_POLYH): break;
    default:
      Msg::Error("Unknown type of element %d (in BasisFactory)", tag);
      return nullptr;
    }
  }

  nodalBasis *ret = nullptr;
#pragma omp critical(getNodalBasis)
  {
    auto inserted = fs.insert(std::make_pair(tag, F));
    if(!inserted.second) delete F;
    ret = inserted.first->second;
    if(fast) fsByTag[tag].store(ret, std::memory_order_release);
  }

  return ret;
}

const JacobianBasis *BasisFactory::getJacobianBasis(int tag, FuncSpaceData fsd)
{
  FuncSpaceData data = fsd.getForNonSerendipitySpace();

  std::pair<int, FuncSpaceData> pairData(tag, data);
  auto it = js.find(pairData);
  if(it != js.end()) return it->second;

  JacobianBasis *J = new JacobianBasis(tag, data);

  std::pair<std::map<std::pair<int, FuncSpaceData>, JacobianBasis *>::const_iterator, bool> inserted;
#pragma omp critical(getJacobianBasis)
  {
    inserted = js.insert(std::make_pair(pairData, J));
    if(!inserted.second) delete J;
  }
  return inserted.first->second;
}

const JacobianBasis *BasisFactory::getJacobianBasis(int tag, int order)
{
  const int type = ElementType::getParentType(tag);
  if(type != TYPE_PYR)
    return getJacobianBasis(tag, FuncSpaceData(type, order, false));
  else
    return getJacobianBasis(
      tag, FuncSpaceData(type, false, order + 1, order, false));
}

const JacobianBasis *BasisFactory::getJacobianBasis(int tag)
{
  const int jacOrder = JacobianBasis::jacobianOrder(tag);
  const int type = ElementType::getParentType(tag);
  if(type != TYPE_PYR)
    return getJacobianBasis(tag, FuncSpaceData(type, jacOrder, false));
  else
    return getJacobianBasis(
      tag, FuncSpaceData(type, false, jacOrder + 2, jacOrder, false));
}

const CondNumBasis *BasisFactory::getCondNumBasis(int tag, int cnOrder)
{
  std::pair<int, int> pairData(tag, cnOrder);
  auto it = cs.find(pairData);
  if(it != cs.end()) return it->second;

  CondNumBasis *M = new CondNumBasis(tag, cnOrder);

  std::pair<std::map<std::pair<int, int>, CondNumBasis *>::const_iterator, bool> inserted;
#pragma omp critical(getCondNumBasis)
  {
    inserted = cs.insert(std::make_pair(pairData, M));
    if(!inserted.second) delete M;
  }
  return inserted.first->second;
}

const GradientBasis *BasisFactory::getGradientBasis(int tag, FuncSpaceData fsd)
{
  FuncSpaceData data = fsd.getForNonSerendipitySpace();

  std::pair<int, FuncSpaceData> pairData(tag, data);
  auto it = gs.find(pairData);
  if(it != gs.end()) return it->second;

  GradientBasis *G = new GradientBasis(tag, data);

  std::pair<std::map<std::pair<int, FuncSpaceData>, GradientBasis *>::const_iterator, bool> inserted;
#pragma omp critical(getGradientBasis)
  {
    inserted = gs.insert(std::make_pair(pairData, G));
    if(!inserted.second) delete G;
  }
  return inserted.first->second;
}

const GradientBasis *BasisFactory::getGradientBasis(int tag, int order)
{
  const int type = ElementType::getParentType(tag);
  return getGradientBasis(tag, FuncSpaceData(type, order, false));
}

const GradientBasis *BasisFactory::getGradientBasis(int tag)
{
  return getGradientBasis(tag, FuncSpaceData(tag));
}

const bezierBasis *BasisFactory::getBezierBasis(FuncSpaceData fsd)
{
  FuncSpaceData data = fsd.getForNonSerendipitySpace();

  auto it = bs.find(data);
  if(it != bs.end()) return it->second;

  bezierBasis *B = new bezierBasis(data);

  std::pair<std::map<FuncSpaceData, bezierBasis *>::const_iterator, bool> inserted;
#pragma omp critical(getBezierBasis)
  {
    inserted = bs.insert(std::make_pair(data, B));
    if(!inserted.second) delete B;
  }
  return inserted.first->second;
}

const bezierBasis *BasisFactory::getBezierBasis(int parentType, int order)
{
  return getBezierBasis(FuncSpaceData(parentType, order, false));
}

const bezierBasis *BasisFactory::getBezierBasis(int tag)
{
  return getBezierBasis(FuncSpaceData(tag));
}

void BasisFactory::clearAll()
{
  for(auto &b : fsByTag) b.store(nullptr, std::memory_order_relaxed);
  auto itF = fs.begin();
  while(itF != fs.end()) {
    delete itF->second;
    itF++;
  }
  fs.clear();

  auto itJ = js.begin();
  while(itJ != js.end()) {
    delete itJ->second;
    itJ++;
  }
  js.clear();

  auto itC = cs.begin();
  while(itC != cs.end()) {
    delete itC->second;
    itC++;
  }
  cs.clear();

  auto itG = gs.begin();
  while(itG != gs.end()) {
    delete itG->second;
    itG++;
  }
  gs.clear();

  auto itB = bs.begin();
  while(itB != bs.end()) {
    delete itB->second;
    itB++;
  }
  bs.clear();
}
