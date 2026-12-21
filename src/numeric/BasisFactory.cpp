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
// lock-free copy of fs by MSH element type, for concurrent lookups (fs itself
// is only accessed in the critical sections)
static std::atomic<nodalBasis *> fsByTag[MSH_MAX_NUM + 1];
std::map<FuncSpaceData, bezierBasis *> BasisFactory::bs;
std::map<std::pair<int, int>, CondNumBasis *> BasisFactory::cs;
std::map<std::pair<int, FuncSpaceData>, JacobianBasis *> BasisFactory::js;
std::map<std::pair<int, FuncSpaceData>, GradientBasis *> BasisFactory::gs;

namespace {

  std::atomic<unsigned long> basisGeneration(0);

  // Thread-local recent lookups; clearAll() bumps the generation so deleted
  // bases are never returned from a cache.
  template <class Basis, int N> class BasisCache {
  private:
    unsigned long _generation = ~0UL;
    int _count = 0;
    int _next = 0;
    int _tags[N];
    FuncSpaceData _spaces[N];
    const Basis *_basis[N];

  public:
    void prepare()
    {
      const unsigned long generation =
        basisGeneration.load(std::memory_order_acquire);
      if(generation != _generation) {
        _generation = generation;
        _count = 0;
        _next = 0;
      }
    }
    const Basis *find(int tag, const FuncSpaceData &space) const
    {
      for(int i = 0; i < _count; ++i)
        if(_tags[i] == tag && _spaces[i] == space) return _basis[i];
      return nullptr;
    }
    const Basis *find(const FuncSpaceData &space) const
    {
      for(int i = 0; i < _count; ++i)
        if(_spaces[i] == space) return _basis[i];
      return nullptr;
    }
    void insert(int tag, const FuncSpaceData &space, const Basis *basis)
    {
      _tags[_next] = tag;
      _spaces[_next] = space;
      _basis[_next] = basis;
      _next = (_next + 1) % N;
      if(_count < N) ++_count;
    }
    void insert(const FuncSpaceData &space, const Basis *basis)
    {
      _spaces[_next] = space;
      _basis[_next] = basis;
      _next = (_next + 1) % N;
      if(_count < N) ++_count;
    }
  };

  thread_local BasisCache<JacobianBasis, 4> jacobianCache;
  thread_local BasisCache<GradientBasis, 4> gradientCache;
  thread_local BasisCache<bezierBasis, 4> bezierCache;

  struct JacobianBasisTagCache {
    unsigned long generation = ~0UL;
    int tag = -1;
    const JacobianBasis *basis = nullptr;
  };

  thread_local JacobianBasisTagCache jacobianTagCache;

} // namespace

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
  jacobianCache.prepare();
  if(const JacobianBasis *cached = jacobianCache.find(tag, fsd))
    return cached;

  FuncSpaceData data = fsd.getForNonSerendipitySpace();

  std::pair<int, FuncSpaceData> pairData(tag, data);
  JacobianBasis *existing = nullptr;
#pragma omp critical(getJacobianBasis)
  {
    auto it = js.find(pairData);
    if(it != js.end()) existing = it->second;
  }
  if(existing) {
    jacobianCache.insert(tag, fsd, existing);
    return existing;
  }

  JacobianBasis *J = new JacobianBasis(tag, data);

  std::pair<std::map<std::pair<int, FuncSpaceData>, JacobianBasis *>::const_iterator, bool> inserted;
#pragma omp critical(getJacobianBasis)
  {
    inserted = js.insert(std::make_pair(pairData, J));
    if(!inserted.second) delete J;
  }
  jacobianCache.insert(tag, fsd, inserted.first->second);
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
  const unsigned long generation =
    basisGeneration.load(std::memory_order_acquire);
  if(jacobianTagCache.generation == generation && jacobianTagCache.tag == tag)
    return jacobianTagCache.basis;

  const int jacOrder = JacobianBasis::jacobianOrder(tag);
  const int type = ElementType::getParentType(tag);
  const JacobianBasis *ret =
    (type != TYPE_PYR) ?
      getJacobianBasis(tag, FuncSpaceData(type, jacOrder, false)) :
      getJacobianBasis(tag,
                       FuncSpaceData(type, false, jacOrder + 2, jacOrder, false));
  jacobianTagCache.generation = generation;
  jacobianTagCache.tag = tag;
  jacobianTagCache.basis = ret;
  return ret;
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
  gradientCache.prepare();
  if(const GradientBasis *cached = gradientCache.find(tag, fsd))
    return cached;

  FuncSpaceData data = fsd.getForNonSerendipitySpace();

  std::pair<int, FuncSpaceData> pairData(tag, data);
  GradientBasis *existing = nullptr;
#pragma omp critical(getGradientBasis)
  {
    auto it = gs.find(pairData);
    if(it != gs.end()) existing = it->second;
  }
  if(existing) {
    gradientCache.insert(tag, fsd, existing);
    return existing;
  }

  GradientBasis *G = new GradientBasis(tag, data);

  std::pair<std::map<std::pair<int, FuncSpaceData>, GradientBasis *>::const_iterator, bool> inserted;
#pragma omp critical(getGradientBasis)
  {
    inserted = gs.insert(std::make_pair(pairData, G));
    if(!inserted.second) delete G;
  }
  gradientCache.insert(tag, fsd, inserted.first->second);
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
  bezierCache.prepare();
  if(const bezierBasis *cached = bezierCache.find(fsd)) return cached;

  FuncSpaceData data = fsd.getForNonSerendipitySpace();

  bezierBasis *existing = nullptr;
#pragma omp critical(getBezierBasis)
  {
    auto it = bs.find(data);
    if(it != bs.end()) existing = it->second;
  }
  if(existing) {
    bezierCache.insert(fsd, existing);
    return existing;
  }

  bezierBasis *B = new bezierBasis(data);

  std::pair<std::map<FuncSpaceData, bezierBasis *>::const_iterator, bool> inserted;
#pragma omp critical(getBezierBasis)
  {
    inserted = bs.insert(std::make_pair(data, B));
    if(!inserted.second) delete B;
  }
  bezierCache.insert(fsd, inserted.first->second);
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
  basisGeneration.fetch_add(1, std::memory_order_acq_rel);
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
