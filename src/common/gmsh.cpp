// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <sstream>
#include <regex>
#include <atomic>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

#include "GmshConfig.h"
#include "GmshDefines.h"
#include "GmshGlobal.h"
#include "MallocUtils.h"
#include "GModel.h"
#include "GModelIO_GEO.h"
#include "GModelIO_OCC.h"
#if defined(HAVE_DISCRETECAD)
#include "DiscreteCADModeler.h"
#endif
#include "GVertex.h"
#include "GEdge.h"
#include "GFace.h"
#include "GRegion.h"
#include "discreteVertex.h"
#include "discreteEdge.h"
#include "discreteFace.h"
#include "discreteRegion.h"
#include "partitionVertex.h"
#include "partitionEdge.h"
#include "partitionFace.h"
#include "partitionRegion.h"
#include "gmshSurface.h"
#include "MVertex.h"
#include "MPoint.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MTetrahedron.h"
#include "MHexahedron.h"
#include "MPrism.h"
#include "MPyramid.h"
#include "MTrihedron.h"
#include "MTHexahedron.h"
#include "MPolygon.h"
#include "MPolyhedron.h"
#include "MVertexRTree.h"
#include "ExtrudeParams.h"
#include "StringUtils.h"
#include "Context.h"
#include "polynomialBasis.h"
#include "pyramidalBasis.h"
#include "THex.h"
#include "THexBasis.h"
#include "THexTemporaryRules.h"
#include "Numeric.h"
#include "OS.h"
#include "Options.h"
#include "OpenFile.h"
#if defined(HAVE_HIERARCHICAL_BASIS)
#include "HierarchicalBasis.h"
#endif
#include "Overlap.h"

#if defined(HAVE_MESH)
#include "Field.h"
#include "meshGFace.h"
#include "meshGFaceDelaunay.h"
#include "robustPredicates.h"
#include "meshGFaceOptimize.h"
#include "meshGRegionDelaunay.h"
#include "meshGRegionBoundaryRecovery.h"
#include "meshGRegionHxt.h"
#include "meshGRegionParallelDelaunay.h"
#include "gmshCrossFields.h"
#include "qualityMeasuresJacobian.h"
#include "meshRenumber.h"
#include "meshTHex.h"
#endif

#if defined(HAVE_POST)
#include "PView.h"
#include "PViewData.h"
#include "PViewDataList.h"
#include "PViewDataGModel.h"
#include "PViewOptions.h"
#endif

#if defined(HAVE_PLUGINS)
#include "PluginManager.h"
#endif

#if defined(HAVE_OPENGL)
#include "drawContext.h"
#endif

#if defined(HAVE_FLTK)
#include "FlGui.h"
#include "openglWindow.h"
#include "onelabActions.h"
#endif

#if defined(HAVE_PARSER)
#include "Parser.h"
#endif

#if defined(HAVE_ONELAB)
#include "onelab.h"
#include "onelabUtils.h"
#endif

// automatically generated C++ and C headers (in gmsh/api)
#include "gmsh.h"
extern "C" {
#include "gmshc.h"
}

static int _initialized = 0;
// copies of the arguments given to initialize(): the caller's go when it
// returns (Python's are temporaries), and the GUI reads them when created
static int _argc = 0;
static char **_argv = nullptr;
static std::vector<std::string> _argvStrings;

static bool _checkInit()
{
  if(!_initialized) {
    CTX::instance()->terminal = 1;
    Msg::Error("Gmsh has not been initialized");
    return false;
  }
  if(!GModel::current()) {
    Msg::Error("Gmsh has no current model");
    return false;
  }
  return true;
}

// gmsh

GMSH_API void gmsh::initialize(int argc, char **argv,
                               const bool readConfigFiles, const bool run)
{
  if(_initialized) {
    Msg::Warning("Gmsh has aleady been initialized");
    return;
  }

  // when running the app, create a model (that will be used in GmshInitialize
  // to e.g. set the project name)
  if(run) new GModel();

  if(GmshInitialize(argc, argv, readConfigFiles, false)) {
    _initialized = 1;
    _argc = argc;
    _argvStrings.assign(argv, argv + argc);
    _argv = new char *[_argc + 1];
    for(int i = 0; i < argc; i++) _argv[i] = &_argvStrings[i][0];
    _argv[_argc] = nullptr;

#if defined(HAVE_FLTK)
    // if the GUI is already running (rare case, but could happen), we're done
    if(FlGui::available()) return;
#endif

    if(run) {
      if(CTX::instance()->batch) {
        if(!Msg::GetGmshClient()) CTX::instance()->terminal = 1;
        GmshBatch();
      }
      else {
        GmshFLTK(argc, argv);
      }
    }
    else {
      // throw an exception as soon as an error occurs, unless the GUI is
      // running (by default the Gmsh app - and thus also when "run" is set -
      // always keeps going after errors)
      CTX::instance()->abortOnError = 2;
      // show messages on the terminal
      CTX::instance()->terminal = 1;
    }
    return;
  }
  Msg::Error("Something went wrong when initializing Gmsh");
}

GMSH_API int gmsh::isInitialized() { return _initialized; }

GMSH_API void gmsh::finalize()
{
  if(!_checkInit()) return;
  if(GmshFinalize()) {
    _argc = 0;
    if(_argv) delete[] _argv;
    _argv = nullptr;
    _argvStrings.clear();
    _initialized = 0;
    return;
  }
  Msg::Error("Something went wrong when finalizing Gmsh");
}

GMSH_API void gmsh::open(const std::string &fileName)
{
  if(!_checkInit()) return;
  if(!GmshOpenProject(fileName))
    Msg::Error("Could not open file '%s'", fileName.c_str());
}

GMSH_API void gmsh::merge(const std::string &fileName)
{
  if(!_checkInit()) return;
  if(!GmshMergeFile(fileName))
    Msg::Error("Could not merge file '%s'", fileName.c_str());
}

GMSH_API void gmsh::write(const std::string &fileName)
{
  if(!_checkInit()) return;
  if(!GmshWriteFile(fileName))
    Msg::Error("Could not write file '%s'", fileName.c_str());
}

GMSH_API void gmsh::clear()
{
  if(!_checkInit()) return;
  if(!GmshClearProject()) Msg::Error("Could not clear project");
}

// gmsh::option

GMSH_API void gmsh::option::setNumber(const std::string &name,
                                      const double value)
{
  if(!_checkInit()) return;
  std::string c, n;
  int i;
  SplitOptionName(name, c, n, i);
  if(!GmshSetOption(c, n, value, i))
    Msg::Error("Could not set option '%s'", name.c_str());
}

GMSH_API void gmsh::option::getNumber(const std::string &name, double &value)
{
  if(!_checkInit()) return;
  std::string c, n;
  int i;
  SplitOptionName(name, c, n, i);
  if(!GmshGetOption(c, n, value, i)) {
    value = 0.;
    Msg::Error("Could not get option '%s'", name.c_str());
  }
}

GMSH_API void gmsh::option::setString(const std::string &name,
                                      const std::string &value)
{
  if(!_checkInit()) return;
  std::string c, n;
  int i;
  SplitOptionName(name, c, n, i);
  if(!GmshSetOption(c, n, value, i))
    Msg::Error("Could not set option '%s'", name.c_str());
}

GMSH_API void gmsh::option::getString(const std::string &name,
                                      std::string &value)
{
  if(!_checkInit()) return;
  std::string c, n;
  int i;
  SplitOptionName(name, c, n, i);
  if(!GmshGetOption(c, n, value, i)) {
    value.clear();
    Msg::Error("Could not get option '%s'", name.c_str());
  }
}

GMSH_API void gmsh::option::setColor(const std::string &name, const int r,
                                     const int g, const int b, const int a)
{
  if(!_checkInit()) return;
  std::string c, n;
  int i;
  SplitOptionName(name, c, n, i);
  // allow "Category.Color.Option" name for compatibility with .geo parser
  n = ReplaceSubString("Color.", "", n);
  unsigned int value = CTX::instance()->packColor(r, g, b, a);
  if(!GmshSetOption(c, n, value, i))
    Msg::Error("Could not set option '%s'", name.c_str());
}

GMSH_API void gmsh::option::getColor(const std::string &name, int &r, int &g,
                                     int &b, int &a)
{
  if(!_checkInit()) return;
  std::string c, n;
  int i;
  SplitOptionName(name, c, n, i);
  // allow "Category.Color.Option" name for compatibility with .geo parser
  n = ReplaceSubString("Color.", "", n);
  unsigned int value;
  if(GmshGetOption(c, n, value, i)) {
    r = CTX::instance()->unpackRed(value);
    g = CTX::instance()->unpackGreen(value);
    b = CTX::instance()->unpackBlue(value);
    a = CTX::instance()->unpackAlpha(value);
  }
  else {
    r = g = b = a = 0;
    Msg::Error("Could not get option '%s'", name.c_str());
  }
}

GMSH_API void gmsh::option::restoreDefaults()
{
  UnlinkFile(CTX::instance()->homeDir + CTX::instance()->sessionFileName);
  UnlinkFile(CTX::instance()->homeDir + CTX::instance()->optionsFileName);
  // what initialize() set for the API (exceptions on errors, messages on the
  // terminal) is not an option to restore
  int abortOnError = CTX::instance()->abortOnError;
  int terminal = CTX::instance()->terminal;
  ReInitOptions(0);
  InitOptionsGUI(0);
  CTX::instance()->abortOnError = abortOnError;
  CTX::instance()->terminal = terminal;
}

// gmsh::model

GMSH_API void gmsh::model::add(const std::string &name)
{
  if(!_checkInit()) return;
  GModel *m = new GModel(name);
  GModel::current(GModel::list.size() - 1);
  if(!m) Msg::Error("Could not add model '%s'", name.c_str());
}

GMSH_API void gmsh::model::remove()
{
  if(!_checkInit()) return;
  GModel *m = GModel::current();
  if(m)
    delete m;
  else
    Msg::Error("Could not remove current model");
}

GMSH_API void gmsh::model::list(std::vector<std::string> &names)
{
  if(!_checkInit()) return;
  for(auto m : GModel::list) names.push_back(m->getName());
}

GMSH_API void gmsh::model::getCurrent(std::string &name)
{
  if(!_checkInit()) return;
  name = GModel::current()->getName();
}

GMSH_API void gmsh::model::setCurrent(const std::string &name)
{
  if(!_checkInit()) return;
  GModel *m = GModel::findByName(name);
  if(!m) {
    Msg::Error("Could not find model '%s'", name.c_str());
    return;
  }
  GModel::setCurrent(m);
  for(auto m : GModel::list) m->setVisibility(0);
  GModel::current()->setVisibility(1);
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::getFileName(std::string &fileName)
{
  if(!_checkInit()) return;
  fileName = GModel::current()->getFileName();
}

GMSH_API void gmsh::model::setFileName(const std::string &fileName)
{
  if(!_checkInit()) return;
  GModel::current()->setFileName(fileName);
}

GMSH_API void gmsh::model::getEntities(vectorpair &dimTags, const int dim)
{
  if(!_checkInit()) return;
  dimTags.clear();
  std::vector<GEntity *> entities;
  GModel::current()->getEntities(entities, dim);
  dimTags.reserve(entities.size());
  for(auto ge : entities)
    dimTags.push_back(std::make_pair(ge->dim(), ge->tag()));
}

GMSH_API void gmsh::model::setEntityName(const int dim, const int tag,
                                         const std::string &name)
{
  if(!_checkInit()) return;
  GModel::current()->setElementaryName(dim, tag, name);
}

GMSH_API void gmsh::model::getEntityName(const int dim, const int tag,
                                         std::string &name)
{
  if(!_checkInit()) return;
  name = GModel::current()->getElementaryName(dim, tag);
}

GMSH_API void gmsh::model::getPhysicalGroups(vectorpair &dimTags, const int dim)
{
  if(!_checkInit()) return;
  dimTags.clear();
  std::map<int, std::vector<GEntity *>> groups[4];
  GModel::current()->getPhysicalGroups(groups);
  for(int d = 0; d < 4; d++) {
    if(dim < 0 || d == dim) {
      for(auto g : groups[d]) { dimTags.push_back(std::make_pair(d, g.first)); }
    }
  }
}

GMSH_API void gmsh::model::getPhysicalGroupsEntities(
  vectorpair &dimTags, std::vector<vectorpair> &entities, const int dim)
{
  if(!_checkInit()) return;
  dimTags.clear();
  entities.clear();
  std::map<int, std::vector<GEntity *>> groups[4];
  GModel::current()->getPhysicalGroups(groups);
  for(int d = 0; d < 4; d++) {
    if(dim < 0 || d == dim) {
      for(auto g : groups[d]) {
        dimTags.push_back(std::make_pair(d, g.first));
        entities.push_back(std::vector<std::pair<int, int>>());
        for(auto ge : g.second) {
          entities.back().push_back(std::make_pair(d, ge->tag()));
        }
      }
    }
  }
}

static std::string _getEntityName(int dim, int tag)
{
  std::stringstream stream;
  switch(dim) {
  case 0: stream << "Point "; break;
  case 1: stream << "Curve "; break;
  case 2: stream << "Surface "; break;
  case 3: stream << "Volume "; break;
  }
  stream << tag;
  return stream.str();
}

GMSH_API void gmsh::model::getEntitiesForPhysicalGroup(const int dim,
                                                       const int tag,
                                                       std::vector<int> &tags)
{
  if(!_checkInit()) return;
  tags.clear();
  std::map<int, std::vector<GEntity *>> groups;
  GModel::current()->getPhysicalGroups(dim, groups);
  auto it = groups.find(tag);
  if(it != groups.end()) {
    for(auto ge : it->second) tags.push_back(ge->tag());
  }
  else {
    Msg::Error("Physical %s does not exist", _getEntityName(dim, tag).c_str());
  }
}

GMSH_API void gmsh::model::getEntitiesForPhysicalName(const std::string &name,
                                                      vectorpair &dimTags)
{
  if(!_checkInit()) return;
  dimTags.clear();
  std::vector<GEntity *> entities;
  GModel::current()->getEntitiesForPhysicalName(name, entities);
  if(entities.size() != 0) {
    for(auto ge : entities) {
      dimTags.push_back(std::make_pair(ge->dim(), ge->tag()));
    }
  }
  else {
    Msg::Error("Physical name '%s' does not exist", name.c_str());
  }
}

GMSH_API void
gmsh::model::getPhysicalGroupsForEntity(const int dim, const int tag,
                                        std::vector<int> &physicalTags)
{
  if(!_checkInit()) return;
  physicalTags.clear();
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  physicalTags = ge->getPhysicalEntities();
}

GMSH_API int gmsh::model::addPhysicalGroup(const int dim,
                                           const std::vector<int> &tags,
                                           const int tag,
                                           const std::string &name)
{
  // FIXME: 1) the "master" physical group definitions are still stored in the
  // buil-in CAD kernel, so that built-in CAD operations (e.g. Coherence) can
  // track physical groups; and 2) the synchronization of the built-in CAD
  // kernel triggers a reset of physical groups in GModel, followed by a
  // copy. So we currently need to maintain both copies when playing with
  // physical groups in the api at the model level.
  if(!_checkInit()) return -1;
  int outTag = tag;
  if(outTag < 0) {
    outTag =
      std::max(GModel::current()->getMaxPhysicalNumber(dim),
               GModel::current()->getGEOInternals()->getMaxPhysicalTag()) +
      1;
  }
  if(!GModel::current()->getGEOInternals()->modifyPhysicalGroup(dim, outTag, 0,
                                                                tags)) {
    Msg::Error("Could not add physical group");
    return -1;
  }
  GModel::current()->addPhysicalGroup(dim, outTag, tags);
  if(!name.empty()) GModel::current()->setPhysicalName(name, dim, outTag);
  return outTag;
}

GMSH_API void gmsh::model::removePhysicalGroups(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  if(dimTags.empty()) {
    GModel::current()->getGEOInternals()->resetPhysicalGroups();
    GModel::current()->removePhysicalGroups();
  }
  else {
    // FIXME: rewrite the unerlying code: it's slow
    for(std::size_t i = 0; i < dimTags.size(); i++) {
      std::vector<int> tags; // empty to delete the group
      GModel::current()->getGEOInternals()->modifyPhysicalGroup(
        dimTags[i].first, dimTags[i].second, 2, tags);
      GModel::current()->removePhysicalGroup(dimTags[i].first,
                                             dimTags[i].second);
    }
  }
}

GMSH_API void gmsh::model::setPhysicalName(const int dim, const int tag,
                                           const std::string &name)
{
  if(!_checkInit()) return;
  GModel::current()->setPhysicalName(name, dim, tag);
}

GMSH_API void gmsh::model::removePhysicalName(const std::string &name)
{
  if(!_checkInit()) return;
  GModel::current()->removePhysicalName(name);
}

GMSH_API void gmsh::model::getPhysicalName(const int dim, const int tag,
                                           std::string &name)
{
  if(!_checkInit()) return;
  name = GModel::current()->getPhysicalName(dim, tag);
}

GMSH_API void gmsh::model::setTag(const int dim, const int tag,
                                  const int newTag)
{
  if(!_checkInit()) return;
  GModel::current()->changeEntityTag(dim, tag, newTag);
}

GMSH_API void gmsh::model::getBoundary(const vectorpair &dimTags,
                                       vectorpair &outDimTags,
                                       const bool combined, const bool oriented,
                                       const bool recursive)
{
  if(!_checkInit()) return;
  outDimTags.clear();
  if(!GModel::current()->getBoundaryTags(dimTags, outDimTags, combined,
                                         oriented, recursive)) {
    Msg::Error("Could not get boundary");
  }
}

GMSH_API void gmsh::model::getAdjacencies(const int dim, const int tag,
                                          std::vector<int> &upward,
                                          std::vector<int> &downward)
{
  if(!_checkInit()) return;
  upward.clear();
  downward.clear();
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  switch(dim) {
  case 0:
    for(auto &e : static_cast<GVertex *>(ge)->edges())
      upward.push_back(e->tag());
    break;
  case 1:
    for(auto &e : static_cast<GEdge *>(ge)->faces()) upward.push_back(e->tag());
    for(auto &e : static_cast<GEdge *>(ge)->vertices())
      downward.push_back(e->tag());
    break;
  case 2:
    for(auto &e : static_cast<GFace *>(ge)->regions())
      upward.push_back(e->tag());
    for(auto &e : static_cast<GFace *>(ge)->edges())
      downward.push_back(e->tag());
    break;
  case 3:
    for(auto &e : static_cast<GRegion *>(ge)->faces())
      downward.push_back(e->tag());
    break;
  }
}

GMSH_API int gmsh::model::isEntityOrphan(const int dim, const int tag)
{
  if(!_checkInit()) return 0;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return 0;
  }
  return ge->isOrphan() ? 1 : 0;
}

GMSH_API void gmsh::model::getEntitiesInBoundingBox(
  const double xmin, const double ymin, const double zmin, const double xmax,
  const double ymax, const double zmax, vectorpair &dimTags, const int dim)
{
  if(!_checkInit()) return;
  dimTags.clear();
  SBoundingBox3d box(xmin, ymin, zmin, xmax, ymax, zmax);
  std::vector<GEntity *> entities;
  GModel::current()->getEntitiesInBox(entities, box, dim);
  for(auto ge : entities)
    dimTags.push_back(std::make_pair(ge->dim(), ge->tag()));
}

GMSH_API void gmsh::model::getBoundingBox(const int dim, const int tag,
                                          double &xmin, double &ymin,
                                          double &zmin, double &xmax,
                                          double &ymax, double &zmax)
{
  if(!_checkInit()) return;
  xmin = ymin = zmin = xmax = ymax = zmax = 0.;
  SBoundingBox3d box;
  if(dim < 0 && tag < 0) {
    box = GModel::current()->bounds();
    if(box.empty()) {
      Msg::Error("Empty bounding box");
      return;
    }
  }
  else {
    GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    box = ge->bounds();
  }
  if(box.empty()) {
    Msg::Error("Empty bounding box");
    return;
  }
  xmin = box.min().x();
  ymin = box.min().y();
  zmin = box.min().z();
  xmax = box.max().x();
  ymax = box.max().y();
  zmax = box.max().z();
}

GMSH_API int gmsh::model::getDimension()
{
  if(!_checkInit()) return -1;
  return GModel::current()->getDim();
}

GMSH_API int gmsh::model::addDiscreteEntity(const int dim, const int tag,
                                            const std::vector<int> &boundary)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  if(outTag < 0) {
    outTag = GModel::current()->getMaxElementaryNumber(dim) + 1;
  }
  GEntity *e = GModel::current()->getEntityByTag(dim, outTag);
  if(e) {
    Msg::Error("%s already exists", _getEntityName(dim, outTag).c_str());
    return -1;
  }
  switch(dim) {
  case 0: {
    discreteVertex *gv = new discreteVertex(GModel::current(), outTag);
    GModel::current()->add(gv);
    break;
  }
  case 1: {
    GVertex *v0 = nullptr, *v1 = nullptr;
    if(boundary.size() >= 1)
      v0 = GModel::current()->getVertexByTag(boundary[0]);
    if(boundary.size() >= 2)
      v1 = GModel::current()->getVertexByTag(boundary[1]);
    discreteEdge *ge = new discreteEdge(GModel::current(), outTag, v0, v1);
    GModel::current()->add(ge);
    break;
  }
  case 2: {
    discreteFace *gf = new discreteFace(GModel::current(), outTag);
    std::vector<int> tagEdges, signEdges;
    for(std::size_t i = 0; i < boundary.size(); i++) {
      tagEdges.push_back(std::abs(boundary[i]));
      signEdges.push_back(gmsh_sign(boundary[i]));
    }
    if(!tagEdges.empty()) gf->setBoundEdges(tagEdges, signEdges);
    GModel::current()->add(gf);
    break;
  }
  case 3: {
    discreteRegion *gr = new discreteRegion(GModel::current(), outTag);
    std::vector<int> tagFaces, signFaces;
    for(std::size_t i = 0; i < boundary.size(); i++) {
      tagFaces.push_back(std::abs(boundary[i]));
      signFaces.push_back(gmsh_sign(boundary[i]));
    }
    if(!tagFaces.empty()) gr->setBoundFaces(tagFaces, signFaces);
    GModel::current()->add(gr);
    break;
  }
  }
  return outTag;
}

GMSH_API void gmsh::model::removeEntities(const vectorpair &dimTags,
                                          const bool recursive)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> removed;
  GModel::current()->remove(dimTags, removed, recursive);
  Msg::Debug("Destroying %zu entities in model", removed.size());
  for(std::size_t i = 0; i < removed.size(); i++) delete removed[i];
}

GMSH_API void gmsh::model::removeEntityName(const std::string &name)
{
  if(!_checkInit()) return;
  GModel::current()->removeElementaryName(name);
}

GMSH_API void gmsh::model::getEntityType(const int dim, const int tag,
                                         std::string &entityType)
{
  if(!_checkInit()) return;
  entityType.clear();
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  entityType = ge->getTypeString();
}

// will be deprecated
GMSH_API void gmsh::model::getType(const int dim, const int tag,
                                   std::string &entityType)
{
  gmsh::model::getEntityType(dim, tag, entityType);
}

GMSH_API void gmsh::model::getEntityProperties(const int dim, const int tag,
                                               std::vector<int> &integers,
                                               std::vector<double> &reals)
{
  if(!_checkInit()) return;
  integers.clear();
  reals.clear();
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  ge->geomProperties(integers, reals);
}

GMSH_API void gmsh::model::getParent(const int dim, const int tag,
                                     int &parentDim, int &parentTag)
{
  if(!_checkInit()) return;
  parentDim = -1;
  parentTag = -1;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  GEntity *parent = ge->getParentEntity();
  if(parent) {
    parentDim = parent->dim();
    parentTag = parent->tag();
  }
}

GMSH_API void gmsh::model::getPartitions(const int dim, const int tag,
                                         std::vector<int> &partitions)
{
  if(!_checkInit()) return;
  partitions.clear();
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  std::vector<int> p;
  if(ge->geomType() == GEntity::PartitionPoint)
    p = static_cast<partitionVertex *>(ge)->getPartitions();
  else if(ge->geomType() == GEntity::PartitionCurve)
    p = static_cast<partitionEdge *>(ge)->getPartitions();
  else if(ge->geomType() == GEntity::PartitionSurface)
    p = static_cast<partitionFace *>(ge)->getPartitions();
  else if(ge->geomType() == GEntity::PartitionVolume)
    p = static_cast<partitionRegion *>(ge)->getPartitions();

  for(std::size_t i = 0; i < p.size(); i++) partitions.push_back(p[i]);
}

GMSH_API int gmsh::model::getNumberOfPartitions()
{
  if(!_checkInit()) return 0;
  return GModel::current()->getNumPartitions();
}

GMSH_API void gmsh::model::getValue(const int dim, const int tag,
                                    const std::vector<double> &parametricCoord,
                                    std::vector<double> &coord)
{
  if(!_checkInit()) return;
  coord.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(dim == 0) {
    coord.push_back(static_cast<GVertex *>(entity)->x());
    coord.push_back(static_cast<GVertex *>(entity)->y());
    coord.push_back(static_cast<GVertex *>(entity)->z());
  }
  else if(dim == 1) {
    GEdge *ge = static_cast<GEdge *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i++) {
      GPoint gp = ge->point(parametricCoord[i]);
      coord.push_back(gp.x());
      coord.push_back(gp.y());
      coord.push_back(gp.z());
    }
  }
  else if(dim == 2) {
    if(parametricCoord.size() % 2) {
      Msg::Error("Number of parametric coordinates should be even");
      return;
    }
    GFace *gf = static_cast<GFace *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i += 2) {
      SPoint2 param(parametricCoord[i], parametricCoord[i + 1]);
      GPoint gp = gf->point(param);
      coord.push_back(gp.x());
      coord.push_back(gp.y());
      coord.push_back(gp.z());
    }
  }
}

GMSH_API void
gmsh::model::getDerivative(const int dim, const int tag,
                           const std::vector<double> &parametricCoord,
                           std::vector<double> &deriv)
{
  if(!_checkInit()) return;
  deriv.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(dim == 1) {
    GEdge *ge = static_cast<GEdge *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i++) {
      SVector3 d = ge->firstDer(parametricCoord[i]);
      deriv.push_back(d.x());
      deriv.push_back(d.y());
      deriv.push_back(d.z());
    }
  }
  else if(dim == 2) {
    if(parametricCoord.size() % 2) {
      Msg::Error("Number of parametric coordinates should be even");
      return;
    }
    GFace *gf = static_cast<GFace *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i += 2) {
      SPoint2 param(parametricCoord[i], parametricCoord[i + 1]);
      std::pair<SVector3, SVector3> d = gf->firstDer(param);
      deriv.push_back(d.first.x());
      deriv.push_back(d.first.y());
      deriv.push_back(d.first.z());
      deriv.push_back(d.second.x());
      deriv.push_back(d.second.y());
      deriv.push_back(d.second.z());
    }
  }
}

GMSH_API void
gmsh::model::getSecondDerivative(const int dim, const int tag,
                                 const std::vector<double> &parametricCoord,
                                 std::vector<double> &deriv)
{
  if(!_checkInit()) return;
  deriv.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(dim == 1) {
    GEdge *ge = static_cast<GEdge *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i++) {
      SVector3 d = ge->secondDer(parametricCoord[i]);
      deriv.push_back(d.x());
      deriv.push_back(d.y());
      deriv.push_back(d.z());
    }
  }
  else if(dim == 2) {
    if(parametricCoord.size() % 2) {
      Msg::Error("Number of parametric coordinates should be even");
      return;
    }
    GFace *gf = static_cast<GFace *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i += 2) {
      SPoint2 param(parametricCoord[i], parametricCoord[i + 1]);
      SVector3 dudu, dvdv, dudv;
      gf->secondDer(param, dudu, dvdv, dudv);
      deriv.push_back(dudu.x());
      deriv.push_back(dudu.y());
      deriv.push_back(dudu.z());
      deriv.push_back(dvdv.x());
      deriv.push_back(dvdv.y());
      deriv.push_back(dvdv.z());
      deriv.push_back(dudv.x());
      deriv.push_back(dudv.y());
      deriv.push_back(dudv.z());
    }
  }
}

GMSH_API void
gmsh::model::getCurvature(const int dim, const int tag,
                          const std::vector<double> &parametricCoord,
                          std::vector<double> &curvatures)
{
  if(!_checkInit()) return;
  curvatures.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(dim == 1) {
    GEdge *ge = static_cast<GEdge *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i++)
      curvatures.push_back(ge->curvature(parametricCoord[i]));
  }
  else if(dim == 2) {
    if(parametricCoord.size() % 2) {
      Msg::Error("Number of parametric coordinates should be even");
      return;
    }
    GFace *gf = static_cast<GFace *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i += 2) {
      SPoint2 param(parametricCoord[i], parametricCoord[i + 1]);
      curvatures.push_back(gf->curvatureMax(param));
    }
  }
}

GMSH_API void gmsh::model::getPrincipalCurvatures(
  const int tag, const std::vector<double> &parametricCoord,
  std::vector<double> &curvaturesMax, std::vector<double> &curvaturesMin,
  std::vector<double> &directionsMax, std::vector<double> &directionsMin)
{
  if(!_checkInit()) return;
  curvaturesMax.clear();
  curvaturesMin.clear();
  directionsMax.clear();
  directionsMin.clear();
  GFace *gf = GModel::current()->getFaceByTag(tag);
  if(!gf) {
    Msg::Error("%s does not exist", _getEntityName(2, tag).c_str());
    return;
  }
  if(parametricCoord.size() % 2) {
    Msg::Error("Number of parametric coordinates should be even");
    return;
  }
  for(std::size_t i = 0; i < parametricCoord.size(); i += 2) {
    SPoint2 param(parametricCoord[i], parametricCoord[i + 1]);
    double cmin, cmax;
    SVector3 dmin, dmax;
    gf->curvatures(param, dmax, dmin, cmax, cmin);
    curvaturesMax.push_back(cmax);
    curvaturesMin.push_back(cmin);
    directionsMax.push_back(dmax.x());
    directionsMax.push_back(dmax.y());
    directionsMax.push_back(dmax.z());
    directionsMin.push_back(dmin.x());
    directionsMin.push_back(dmin.y());
    directionsMin.push_back(dmin.z());
  }
}

GMSH_API void gmsh::model::getNormal(const int tag,
                                     const std::vector<double> &parametricCoord,
                                     std::vector<double> &normals)
{
  if(!_checkInit()) return;
  normals.clear();
  GFace *gf = GModel::current()->getFaceByTag(tag);
  if(!gf) {
    Msg::Error("%s does not exist", _getEntityName(2, tag).c_str());
    return;
  }
  if(parametricCoord.size() % 2) {
    Msg::Error("Number of parametric coordinates should be even");
    return;
  }
  for(std::size_t i = 0; i < parametricCoord.size(); i += 2) {
    SPoint2 param(parametricCoord[i], parametricCoord[i + 1]);
    SVector3 n = gf->normal(param);
    normals.push_back(n.x());
    normals.push_back(n.y());
    normals.push_back(n.z());
  }
}

GMSH_API void
gmsh::model::getParametrization(const int dim, const int tag,
                                const std::vector<double> &coord,
                                std::vector<double> &parametricCoord)
{
  if(!_checkInit()) return;
  parametricCoord.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(coord.size() % 3) {
    Msg::Error("Number of coordinates should be a multiple of 3");
    return;
  }
  if(dim == 1) {
    GEdge *ge = static_cast<GEdge *>(entity);
    for(std::size_t i = 0; i < coord.size(); i += 3) {
      SPoint3 p(coord[i], coord[i + 1], coord[i + 2]);
      double t = ge->parFromPoint(p);
      parametricCoord.push_back(t);
    }
  }
  else if(dim == 2) {
    GFace *gf = static_cast<GFace *>(entity);
    for(std::size_t i = 0; i < coord.size(); i += 3) {
      SPoint3 p(coord[i], coord[i + 1], coord[i + 2]);
      SPoint2 uv = gf->parFromPoint(p, true, true);
      parametricCoord.push_back(uv.x());
      parametricCoord.push_back(uv.y());
    }
  }
}

GMSH_API void gmsh::model::getParametrizationBounds(const int dim,
                                                    const int tag,
                                                    std::vector<double> &min,
                                                    std::vector<double> &max)
{
  if(!_checkInit()) return;
  min.clear();
  max.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  for(int dim = 0; dim < entity->dim(); dim++) {
    Range<double> r = entity->parBounds(dim);
    min.push_back(r.low());
    max.push_back(r.high());
  }
}

GMSH_API int gmsh::model::isInside(const int dim, const int tag,
                                   const std::vector<double> &coord,
                                   const bool parametric)
{
  if(!_checkInit()) return -1;
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return 0;
  }
  int num = 0;
  if(parametric) {
    if(dim == 1) {
      GEdge *ge = static_cast<GEdge *>(entity);
      for(std::size_t i = 0; i < coord.size(); i++) {
        if(ge->containsParam(coord[i])) num++;
      }
    }
    else if(dim == 2) {
      GFace *gf = static_cast<GFace *>(entity);
      if(coord.size() % 2) {
        Msg::Error("Number of parametric coordinates should be even");
        return num;
      }
      for(std::size_t i = 0; i < coord.size(); i += 2) {
        SPoint2 param(coord[i], coord[i + 1]);
        if(gf->containsParam(param)) num++;
      }
    }
  }
  else {
    if(coord.size() % 3) {
      Msg::Error("Number of coordinates should be a multiple of 3");
      return 0;
    }
    for(std::size_t i = 0; i < coord.size(); i += 3) {
      SPoint3 pt(coord[i], coord[i + 1], coord[i + 2]);
      if(entity->isFullyDiscrete()) { // query the mesh
        SPoint3 uvw;
        MElement *e =
          GModel::current()->getMeshElementByCoord(pt, uvw, entity->dim());
        if(e) {
          int entityTag;
          e = GModel::current()->getMeshElementByTag(e->getNum(), entityTag);
          if(e && entityTag == entity->tag()) num++;
        }
      }
      else { // query the CAD
        if(entity->containsPoint(pt)) num++;
      }
    }
  }
  return num;
}

GMSH_API void gmsh::model::reparametrizeOnSurface(
  const int dim, const int tag, const std::vector<double> &parametricCoord,
  const int surfaceTag, std::vector<double> &surfaceParametricCoord,
  const int which)
{
  if(!_checkInit()) return;
  surfaceParametricCoord.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  GFace *gf = GModel::current()->getFaceByTag(surfaceTag);
  if(!gf) {
    Msg::Error("%s does not exist", _getEntityName(2, surfaceTag).c_str());
    return;
  }
  if(dim == 0) {
    GVertex *gv = static_cast<GVertex *>(entity);
    SPoint2 p = gv->reparamOnFace(gf, which);
    surfaceParametricCoord.push_back(p.x());
    surfaceParametricCoord.push_back(p.y());
  }
  else if(dim == 1) {
    GEdge *ge = static_cast<GEdge *>(entity);
    for(std::size_t i = 0; i < parametricCoord.size(); i++) {
      SPoint2 p = ge->reparamOnFace(gf, parametricCoord[i], which);
      surfaceParametricCoord.push_back(p.x());
      surfaceParametricCoord.push_back(p.y());
    }
  }
}

GMSH_API void gmsh::model::getClosestPoint(const int dim, const int tag,
                                           const std::vector<double> &coord,
                                           std::vector<double> &closestCoord,
                                           std::vector<double> &parametricCoord)
{
  if(!_checkInit()) return;
  closestCoord.clear();
  parametricCoord.clear();
  GEntity *entity = GModel::current()->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(coord.size() % 3) {
    Msg::Error("Number of coordinates should be a multiple of 3");
    return;
  }
  if(dim == 1) {
    GEdge *ge = static_cast<GEdge *>(entity);
    for(std::size_t i = 0; i < coord.size(); i += 3) {
      SPoint3 p(coord[i], coord[i + 1], coord[i + 2]);
      double t = 0.;
      GPoint pp = ge->closestPoint(p, t);
      closestCoord.push_back(pp.x());
      closestCoord.push_back(pp.y());
      closestCoord.push_back(pp.z());
      parametricCoord.push_back(t);
    }
  }
  else if(dim == 2) {
    GFace *gf = static_cast<GFace *>(entity);
    for(std::size_t i = 0; i < coord.size(); i += 3) {
      SPoint3 p(coord[i], coord[i + 1], coord[i + 2]);
      double uv[2] = {0, 0};
      GPoint pp = gf->closestPoint(p, uv);
      closestCoord.push_back(pp.x());
      closestCoord.push_back(pp.y());
      closestCoord.push_back(pp.z());
      parametricCoord.push_back(pp.u());
      parametricCoord.push_back(pp.v());
    }
  }
  else {
    Msg::Error(
      "Closet point calculation only for entities of dimension 1 or 2");
  }
}

GMSH_API void gmsh::model::setVisibility(const vectorpair &dimTags,
                                         const int value, const bool recursive)
{
  if(!_checkInit()) return;
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    GEntity *ge = GModel::current()->getEntityByTag(
      dimTags[i].first, std::abs(dimTags[i].second));
    if(ge) ge->setVisibility(value, recursive);
  }
}

GMSH_API void gmsh::model::getVisibility(const int dim, const int tag,
                                         int &value)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    value = 0;
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  value = ge->getVisibility();
}

GMSH_API void gmsh::model::setVisibilityPerWindow(const int value,
                                                  const int windowIndex)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  // (the windows are those of the GUI: none without it)
  if(!FlGui::available()) return;
  FlGui::instance()->setCurrentOpenglWindow(windowIndex);
  drawContext *ctx = FlGui::instance()->getCurrentDrawContext();
  GModel *m = GModel::current();
  if(value)
    ctx->show(m);
  else
    ctx->hide(m);
#endif
}

GMSH_API void gmsh::model::setColor(const vectorpair &dimTags, const int r,
                                    const int g, const int b, const int a,
                                    const bool recursive)
{
  if(!_checkInit()) return;
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    GEntity *ge = GModel::current()->getEntityByTag(
      dimTags[i].first, std::abs(dimTags[i].second));
    if(ge) {
      unsigned int val = CTX::instance()->packColor(r, g, b, a);
      ge->setColor(val, recursive);
    }
  }
}

GMSH_API void gmsh::model::getColor(const int dim, const int tag, int &r,
                                    int &g, int &b, int &a)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    r = g = b = a = 0;
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  unsigned int value = ge->getColor();
  r = CTX::instance()->unpackRed(value);
  g = CTX::instance()->unpackGreen(value);
  b = CTX::instance()->unpackBlue(value);
  a = CTX::instance()->unpackAlpha(value);
}

GMSH_API void gmsh::model::setCoordinates(const int tag, const double x,
                                          const double y, const double z)
{
  if(!_checkInit()) return;
  GVertex *gv = GModel::current()->getVertexByTag(tag);
  if(!gv) {
    Msg::Error("%s does not exist", _getEntityName(0, tag).c_str());
    return;
  }
  GPoint p(x, y, z);
  gv->setPosition(p);
}

GMSH_API void gmsh::model::getAttributeNames(std::vector<std::string> &names)
{
  if(!_checkInit()) return;
  names.clear();
  for(auto a : GModel::current()->getAttributes()) names.push_back(a.first);
}

GMSH_API void gmsh::model::getAttribute(const std::string &name,
                                        std::vector<std::string> &values)
{
  if(!_checkInit()) return;
  values = GModel::current()->getAttributes()[name];
}

GMSH_API void gmsh::model::setAttribute(const std::string &name,
                                        const std::vector<std::string> &values)
{
  if(!_checkInit()) return;
  GModel::current()->getAttributes()[name] = values;
}

GMSH_API void gmsh::model::removeAttribute(const std::string &name)
{
  if(!_checkInit()) return;
  GModel::current()->getAttributes().erase(name);
}

// gmsh::model::mesh

GMSH_API void gmsh::model::mesh::generate(const int dim)
{
  if(!_checkInit()) return;
  GModel::current()->mesh(dim);
  CTX::instance()->meshChanged();
}

GMSH_API void
gmsh::model::mesh::partition(const int numPart,
                             const std::vector<std::size_t> &elementTags,
                             const std::vector<int> &partitions)
{
  if(!_checkInit()) return;
  std::vector<std::pair<MElement *, int>> epart;
  if(elementTags.size()) {
    if(elementTags.size() != partitions.size()) {
      Msg::Error("Number of element tags (%d) does not match number of "
                 "partitions (%d)",
                 elementTags.size(), partitions.size());
      return;
    }
    epart.reserve(elementTags.size());
    for(std::size_t i = 0; i < elementTags.size(); i++) {
      MElement *el = GModel::current()->getMeshElementByTag(elementTags[i]);
      if(el)
        epart.push_back(std::make_pair(el, partitions[i]));
      else
        Msg::Error("Unknown element %zu", elementTags[i]);
    }
  }
  GModel::current()->partitionMesh(
    numPart >= 0 ? numPart : CTX::instance()->mesh.numPartitions, epart);
  CTX::instance()->meshChanged();
}

GMSH_API int gmsh::model::mesh::createOverlaps(const int layers,
                                                const bool createBoundaries)
{
  if(!_checkInit()) return -1;
  return GModel::current()->createOverlaps(layers, createBoundaries);
}

template <int dim>
static void _findPartitionForDim(const int tag, const int partition,
                                 std::vector<int> &entities,
                                 GModel *const model)
{
  using Entity = typename EntityTraits<dim>::Entity;
  using PartitionEntity = typename EntityTraits<dim>::PartitionEntity;
  std::vector<Entity *> partitionEntities;
  if constexpr(dim == 0) {
    partitionEntities =
      std::vector<Entity *>(model->firstVertex(), model->lastVertex());
  }
  else if constexpr(dim == 1) {
    partitionEntities =
      std::vector<Entity *>(model->firstEdge(), model->lastEdge());
  }
  else if constexpr(dim == 2) {
    partitionEntities =
      std::vector<Entity *>(model->firstFace(), model->lastFace());
  }
  else if constexpr(dim == 3) {
    partitionEntities =
      std::vector<Entity *>(model->firstRegion(), model->lastRegion());
  }

  // Keep partitioned entities on this partition
  for(Entity *e : partitionEntities) {
    auto pe = dynamic_cast<PartitionEntity *>(e);
    if(!pe) continue;
    auto partitions = pe->getPartitions();
    if(std::find(partitions.begin(), partitions.end(), partition) !=
       partitions.end()) {
      auto parent = pe->getParentEntity();
      if(parent && parent->tag() == tag && parent->dim() == dim) {
        entities.push_back(pe->tag());
      }
    }
  }
}

template <int dim>
static void _findOverlapsOfDim(const int tag, const int partition,
                               std::vector<int> &overlapEntities,
                               const OverlapManager &mgr)
{
  using OverlapEntity = typename EntityTraits<dim>::OverlapEntity;
  const auto &allOverlaps =
    std::get<std::vector<OverlapEntity *>>(mgr.getAllOverlaps());
  for(OverlapEntity *oe : allOverlaps) {
    if(!oe) {
      Msg::Error("Null overlapEntity pointer found");
      continue;
    }
    auto covered = oe->getCovered();
    if(!covered || !covered->getParentEntity()) continue;
    if(covered->getParentEntity()->tag() == tag &&
       oe->owningPartition() == partition) {
      overlapEntities.push_back(oe->tag());
    }
  }
}

template <int dim>
static const auto &_getOverlapOfBoundaries(const OverlapManager &mgr)
{
  if constexpr(dim == 2) { return mgr.getOverlapOfBoundaries2D(); }
  else if constexpr(dim == 3) {
    return mgr.getOverlapOfBoundaries3D();
  }
  else {
    static_assert(dim == 2 || dim == 3,
                  "Unsupported dimension for boundary overlaps");
  }
}


// dim is model dimension, so we look for entities of dimension dim-1
template <int dim>
static void _findOverlapOfBoundary(const int tag, const int partition,
                                   std::vector<int> &overlapEntities,
                                   GModel *const model,
                                   const OverlapManager &mgr)
{
  if constexpr(dim != 2 && dim != 3) return;

  using BoundaryEntity = typename EntityTraits<dim - 1>::Entity;
  BoundaryEntity *entity = nullptr;
  if constexpr(dim == 2)
    entity = model->getEdgeByTag(tag);
  else if constexpr(dim == 3)
    entity = model->getFaceByTag(tag);
  auto collectFrom = [&](const auto &map) {
    auto it = map.find(entity);
    if(it == map.end()) { return; }
    for(auto *pe : it->second) {
      const auto &partitions = pe->getPartitions();
      if(partitions.size() != 1) {
        Msg::Error("Overlap of boundary should have exactly one partition, "
                   "found %zu",
                   partitions.size());
        continue;
      }
      if(partitions.front() == partition) {
        overlapEntities.push_back(pe->tag());
      }
    }
  };
  // Only plain overlaps of boundaries: inner boundaries lying on an internal
  // interface are a distinct class, queried with getOverlapInterfaceBoundary
  collectFrom(_getOverlapOfBoundaries<dim>(mgr));
}

GMSH_API void gmsh::model::mesh::getPartitionEntities(
  const int dim, const int tag, const int partition, std::vector<int> &entities,
  std::vector<int> &overlapEntities, const int overlapIndex)
{
  if(!_checkInit()) return;
  entities.clear();
  overlapEntities.clear();
  GModel *model = GModel::current();

  int modelDim = model->getDim();
  // For the inner parts
  switch(dim) {
  case 0: _findPartitionForDim<0>(tag, partition, entities, model); break;
  case 1: _findPartitionForDim<1>(tag, partition, entities, model); break;
  case 2: _findPartitionForDim<2>(tag, partition, entities, model); break;
  case 3: _findPartitionForDim<3>(tag, partition, entities, model); break;
  default:
    Msg::Error("findPartition is not supported for dimension %d", dim);
    return;
  }

  // Overlaps: if dim == modelDim, return the usual overlaps. If dim ==
  // modelDim - 1, return overlap of boundaries. Else, nothing
  if(overlapIndex < 0 ||
     overlapIndex >= (int)model->getOverlapManagers().size()) {
    // Only the default overlapIndex == 0 stays silent on an overlap-free
    // model, so plain partition queries keep working; an explicit index is
    // always an error
    if(overlapIndex != 0 || !model->getOverlapManagers().empty())
      Msg::Error("getPartitionEntities: overlap index %d out of range "
                 "(have %zu managers)",
                 overlapIndex, model->getOverlapManagers().size());
    return;
  }
  const auto &mgr = model->getOverlapManagers().at(overlapIndex);
  if(dim == modelDim) {
    if(dim == 2)
      _findOverlapsOfDim<2>(tag, partition, overlapEntities, mgr);
    else if(dim == 3)
      _findOverlapsOfDim<3>(tag, partition, overlapEntities, mgr);
  }
  else if(dim == modelDim - 1) {
    if(modelDim == 2) {
      _findOverlapOfBoundary<2>(tag, partition, overlapEntities, model, mgr);
    }
    else if(modelDim == 3) {
      _findOverlapOfBoundary<3>(tag, partition, overlapEntities, model, mgr);
    }
  }
}

GMSH_API void gmsh::model::mesh::getOverlapBoundary(const int dim,
                                                    const int tag,
                                                    const int partition,
                                                    std::vector<int> &entities,
                                                    const int overlapIndex)
{
  if(!_checkInit()) return;
  entities.clear();
  GModel *model = GModel::current();
  if(overlapIndex < 0 ||
     overlapIndex >= (int)model->getOverlapManagers().size()) {
    Msg::Error("getOverlapBoundary: overlap index %d out of range "
               "(have %zu managers)",
               overlapIndex, model->getOverlapManagers().size());
    return;
  }
  const auto &mgr = model->getOverlapManagers().at(overlapIndex);
  if(dim == 2) {
    GFace *face = model->getFaceByTag(tag);
    if(!face) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    const auto &boundaries = mgr.getOverlapInnerBoundaries2D();
    auto it = boundaries.find(face);
    if(it != boundaries.end()) {
      for(const auto &pe : it->second) {
        if(pe->numPartitions() != 1) {
          Msg::Error("Overlap boundary should have exactly one partition, "
                     "found %zu",
                     pe->numPartitions());
          continue;
        }
        if(pe->getPartition(0) == partition) entities.push_back(pe->tag());
      }
    }
  }
  else if(dim == 3) {
    GRegion *region = model->getRegionByTag(tag);
    if(!region) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    const auto &boundaries = mgr.getOverlapInnerBoundaries3D();
    auto it = boundaries.find(region);
    if(it != boundaries.end()) {
      for(const auto &pe : it->second) {
        if(pe->numPartitions() != 1) {
          Msg::Error("Overlap boundary should have exactly one partition, "
                     "found %zu",
                     pe->numPartitions());
          continue;
        }
        if(pe->getPartition(0) == partition) entities.push_back(pe->tag());
      }
    }
  }
  else {
    Msg::Error("Inner boundary search is not supported for dimension %d", dim);
  }
}

GMSH_API void gmsh::model::mesh::getOverlapInterfaceBoundary(
  const int dim, const int tag, const int partition,
  std::vector<int> &entityTags, const int overlapIndex)
{
  if(!_checkInit()) return;
  entityTags.clear();
  GModel *model = GModel::current();
  if(overlapIndex < 0 ||
     overlapIndex >= (int)model->getOverlapManagers().size()) {
    Msg::Error("getOverlapInterfaceBoundary: overlap index %d out of range "
               "(have %zu managers)",
               overlapIndex, model->getOverlapManagers().size());
    return;
  }
  const auto &mgr = model->getOverlapManagers().at(overlapIndex);
  // Note: (dim, tag) is the *interface* entity (dim-1 of the model), unlike
  // getOverlapBoundary which takes the dim-D parent entity
  if(dim == 1) {
    GEdge *edge = model->getEdgeByTag(tag);
    if(!edge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    const auto &boundaries = mgr.getInnerBoundariesOnInterface2D();
    auto it = boundaries.find(edge);
    if(it == boundaries.end()) { return; }
    for(const auto &pe : it->second) {
      if(pe->numPartitions() != 1) {
        Msg::Error("Overlap interface boundary should have exactly one "
                   "partition, found %zu",
                   pe->numPartitions());
        continue;
      }
      if(pe->getPartition(0) == partition) entityTags.push_back(pe->tag());
    }
  }
  else if(dim == 2) {
    GFace *face = model->getFaceByTag(tag);
    if(!face) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    const auto &boundaries = mgr.getInnerBoundariesOnInterface3D();
    auto it = boundaries.find(face);
    if(it == boundaries.end()) { return; }
    for(const auto &pf : it->second) {
      if(pf->numPartitions() != 1) {
        Msg::Error("Overlap interface boundary should have exactly one "
                   "partition, found %zu",
                   pf->numPartitions());
        continue;
      }
      if(pf->getPartition(0) == partition) entityTags.push_back(pf->tag());
    }
  }
  else {
    Msg::Error("Interface boundary search is not supported for dimension %d",
               dim);
  }
}

GMSH_API void gmsh::model::mesh::getBoundaryOverlapParent(const int dim,
                                                          const int tag,
                                                          int &parentTag,
                                                          const int overlapIndex)
{
  if(!_checkInit()) return;
  GModel *model = GModel::current();
  if(overlapIndex < 0 ||
     overlapIndex >= (int)model->getOverlapManagers().size()) {
    Msg::Error("getBoundaryOverlapParent: overlap index %d out of range "
               "(have %zu managers)",
               overlapIndex, model->getOverlapManagers().size());
    parentTag = -1;
    return;
  }
  const auto &mgr = model->getOverlapManagers().at(overlapIndex);
  GEntity *entity = model->getEntityByTag(dim, tag);
  if(!entity) {
    Msg::Error("getBoundaryOverlapParent: no entity of dimension %d and "
               "tag %d",
               dim, tag);
    parentTag = -1;
    return;
  }
  if(dim == 3 || dim == 0) {
    Msg::Error("getBoundaryOverlapParent: only supported for 1D and 2D "
               "entities");
    parentTag = -1;
    return;
  }
  if(dim == 1) {
    partitionEdge *pe = dynamic_cast<partitionEdge *>(entity);
    if(!pe) {
      Msg::Warning("getBoundaryOverlapParent: entity (dim=%d, tag=%d) is not "
                   "a partitionEdge",
                   dim, tag);
      parentTag = -1;
      return;
    }
    const auto &dict = std::get<std::unordered_map<partitionEdge *, GFace *>>(
      mgr.getBoundaryOfOverlapCreators());
    auto it = dict.find(pe);
    if(it == dict.end()) {
      Msg::Warning("getBoundaryOverlapParent: no creating entity found for "
                   "partitionEdge (dim=%d, tag=%d)",
                   dim, tag);
      parentTag = -1;
      return;
    }
    parentTag = it->second->tag();
  }
  else if(dim == 2) {
    partitionFace *pf = dynamic_cast<partitionFace *>(entity);
    if(!pf) {
      Msg::Warning("getBoundaryOverlapParent: entity (dim=%d, tag=%d) is not "
                   "a partitionFace",
                   dim, tag);
      parentTag = -1;
      return;
    }
    const auto &dict = std::get<std::unordered_map<partitionFace *, GRegion *>>(
      mgr.getBoundaryOfOverlapCreators());
    auto it = dict.find(pf);
    if(it == dict.end()) {
      Msg::Warning("getBoundaryOverlapParent: no creating entity found for "
                   "partitionFace (dim=%d, tag=%d)",
                   dim, tag);
      parentTag = -1;
      return;
    }
    parentTag = it->second->tag();
  }
}

GMSH_API void gmsh::model::mesh::getOverlapOverlappedEntity(
  const int dim, const int overlapTag, int &overlappedEntityTag,
  const int overlapIndex)
{
  if(!_checkInit()) return;
  GModel *model = GModel::current();
  if(overlapIndex < 0 ||
     overlapIndex >= (int)model->getOverlapManagers().size()) {
    Msg::Error("getOverlapOverlappedEntity: overlap index %d out of range "
               "(have %zu managers)",
               overlapIndex, model->getOverlapManagers().size());
    overlappedEntityTag = -1;
    return;
  }
  const auto &mgr = model->getOverlapManagers().at(overlapIndex);
  GEntity *entity = model->getEntityByTag(dim, overlapTag);
  if(!entity) {
    Msg::Warning("getOverlapOverlappedEntity: no entity of dimension %d and "
                 "tag %d",
                 dim, overlapTag);
    overlappedEntityTag = -1;
    return;
  }
  // Check for volume/surface overlaps (overlapRegion / overlapFace)
  if(dim == 2) {
    if(entity->geomType() == GEntity::OverlapSurface) {
      overlapFace *of = static_cast<overlapFace *>(entity);
      overlappedEntityTag = of->getCovered()->tag();
      return;
    }
  }
  else if(dim == 3) {
    if(entity->geomType() == GEntity::OverlapVolume) {
      overlapRegion *or_ = static_cast<overlapRegion *>(entity);
      overlappedEntityTag = or_->getCovered()->tag();
      return;
    }
  }
  // Check for boundary overlaps (partitionEdge / partitionFace stored in
  // _overlapOfBoundaries maps). These are partition entities at dim = modelDim-1
  // that overlap a boundary entity.
  if(dim == 1) {
    partitionEdge *pe = dynamic_cast<partitionEdge *>(entity);
    if(pe) {
      const auto &overlapOfBnds = mgr.getOverlapOfBoundaries2D();
      for(const auto &[edge, pes] : overlapOfBnds) {
        for(const auto *p : pes) {
          if(p->tag() == overlapTag) {
            overlappedEntityTag = edge->tag();
            return;
          }
        }
      }
      // Inner boundaries on an interface also lie on an underlying entity
      for(const auto &[edge, pes] : mgr.getInnerBoundariesOnInterface2D()) {
        for(const auto *p : pes) {
          if(p->tag() == overlapTag) {
            overlappedEntityTag = edge->tag();
            return;
          }
        }
      }
    }
  }
  else if(dim == 2) {
    partitionFace *pf = dynamic_cast<partitionFace *>(entity);
    if(pf) {
      const auto &overlapOfBnds = mgr.getOverlapOfBoundaries3D();
      for(const auto &[face, pfs] : overlapOfBnds) {
        for(const auto *p : pfs) {
          if(p->tag() == overlapTag) {
            overlappedEntityTag = face->tag();
            return;
          }
        }
      }
      // Inner boundaries on an interface also lie on an underlying entity
      for(const auto &[face, pfs] : mgr.getInnerBoundariesOnInterface3D()) {
        for(const auto *p : pfs) {
          if(p->tag() == overlapTag) {
            overlappedEntityTag = face->tag();
            return;
          }
        }
      }
    }
  }
  overlappedEntityTag = -1;
}

GMSH_API void gmsh::model::mesh::unpartition()
{
  if(!_checkInit()) return;
  GModel::current()->unpartitionMesh();
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::writePartitions(
  const std::string &fileName, const std::vector<int> &partitions)
{
  if(!_checkInit()) return;
  if(!GModel::current()->writeMSHPartitions(
       fileName, partitions,
       CTX::instance()->mesh.mshFileVersion,
       CTX::instance()->mesh.binary,
       CTX::instance()->mesh.saveAll,
       CTX::instance()->mesh.saveParametric,
       CTX::instance()->mesh.scalingFactor))
    Msg::Error("Could not write partitions to file '%s'", fileName.c_str());
}

GMSH_API void gmsh::model::mesh::refine()
{
  if(!_checkInit()) return;
  GModel::current()->refineMesh(CTX::instance()->mesh.secondOrderLinear,
                                CTX::instance()->mesh.algoSubdivide == 1,
                                CTX::instance()->mesh.algoSubdivide == 2,
                                CTX::instance()->mesh.algoSubdivide == 3);
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::recombine()
{
  if(!_checkInit()) return;
  GModel::current()->recombineMesh();
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::optimize(const std::string &how,
                                          const bool force, const int niter,
                                          const vectorpair &dimTags, double quality)
{
  if(!_checkInit()) return;
  if(dimTags.size()) {
    Msg::Warning(
      "Optimization of specified model entities is not interfaced yet");
  }
  GModel::current()->optimizeMesh(how, force, niter, quality);
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::computeCrossField(std::vector<int> &tags)
{
  if(!_checkInit()) return;
  tags.clear();
#if defined(HAVE_MESH)
  if(computeCrossField(GModel::current(), tags)) {
    Msg::Error("Could not compute cross field");
    return;
  }
#else
  Msg::Error("computeCrossField requires the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::splitQuadrangles(const double quality,
                                                  const int tag)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  std::vector<GEntity *> entities;
  if(tag < 0) { GModel::current()->getEntities(entities, 2); }
  else {
    GEntity *ge = GModel::current()->getEntityByTag(2, tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(2, tag).c_str());
      return;
    }
    entities.push_back(ge);
  }
  for(std::size_t i = 0; i < entities.size(); i++) {
    GFace *gf = static_cast<GFace *>(entities[i]);
    quadsToTriangles(gf, quality);
  }
  CTX::instance()->meshChanged();
#else
  Msg::Error("splitQuadrangles requires the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::createTHex()
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  CreateTHex(GModel::current());
  CTX::instance()->meshChanged();
#else
  Msg::Error("createTHex requires the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::setOrder(const int order)
{
  if(!_checkInit()) return;
  GModel::current()->setOrderN(order, CTX::instance()->mesh.secondOrderLinear,
                               CTX::instance()->mesh.secondOrderIncomplete,
                               CTX::instance()->mesh.meshOnlyVisible);
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::getLastEntityError(vectorpair &dimTags)
{
  if(!_checkInit()) return;
  dimTags.clear();
  std::vector<GEntity *> e = GModel::current()->getLastMeshEntityError();
  for(std::size_t i = 0; i < e.size(); i++)
    dimTags.push_back(std::make_pair(e[i]->dim(), e[i]->tag()));
}

GMSH_API void
gmsh::model::mesh::getLastNodeError(std::vector<std::size_t> &nodeTags)
{
  if(!_checkInit()) return;
  nodeTags.clear();
  std::vector<MVertex *> v = GModel::current()->getLastMeshVertexError();
  for(std::size_t i = 0; i < v.size(); i++) nodeTags.push_back(v[i]->getNum());
}

GMSH_API void gmsh::model::mesh::clear(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    int dim = dimTags[i].first;
    int tag = dimTags[i].second;
    GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    entities.push_back(ge);
  }
  GModel::current()->deleteMesh(entities);
}

GMSH_API void
gmsh::model::mesh::removeElements(const int dim, const int tag,
                                  const std::vector<std::size_t> &elementTags)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(elementTags.empty()) { ge->removeElements(true); }
  else {
    for(auto t : elementTags) {
      MElement *e = GModel::current()->getMeshElementByTag(t);
      if(!e) { Msg::Error("Unknown element %zu", t); }
      else {
        ge->removeElement(e, true);
      }
    }
  }
  ge->deleteVertexArrays();
  GModel::current()->destroyMeshCaches();
  // we leave the user to call reclassifyNodes()
}

GMSH_API void gmsh::model::mesh::reverse(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  GModel::current()->getEntities(entities, dimTags);
  for(auto ge : entities) {
    for(std::size_t j = 0; j < ge->getNumMeshElements(); j++) {
      ge->getMeshElement(j)->reverse();
    }
  }
  GModel::current()->destroyMeshCaches();
}

GMSH_API void
gmsh::model::mesh::reverseElements(const std::vector<std::size_t> &elementTags)
{
  if(!_checkInit()) return;
  for(auto const tag : elementTags) {
    MElement *e = GModel::current()->getMeshElementByTag(tag);
    if(e) { e->reverse(); }
    else {
      Msg::Error("Could not find element %d", tag);
    }
  }
  GModel::current()->destroyMeshCaches();
}

GMSH_API void
gmsh::model::mesh::affineTransform(const std::vector<double> &affineTransform,
                                   const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  GModel::current()->getEntities(entities, dimTags);
  for(auto ge : entities) {
    for(std::size_t j = 0; j < ge->getNumMeshVertices(); j++) {
      MVertex *v = ge->getMeshVertex(j);
      SPoint3 pt = v->point();
      if(pt.transform(affineTransform))
        v->setXYZ(pt);
      else
        Msg::Error("Could not transform node %d (%g, %g, %g) on %s",
                   v->getNum(), v->x(), v->y(), v->z(),
                   _getEntityName(ge->dim(), ge->tag()).c_str());
    }
  }
  // the sub-simplices computed for the polygons and polyhedra depend on the
  // positions of the nodes (a mirrored tetrahedron is negative): compute them
  // again when needed
  for(auto gf : GModel::current()->getFaces())
    for(auto p : gf->polygons)
      if(!p->hasGivenTriangles()) p->setTriangles({});
  for(auto gr : GModel::current()->getRegions())
    for(auto p : gr->polyhedra)
      if(!p->hasGivenTetrahedra()) p->setTetrahedra({});
  // the nodes moved: what is drawn of the mesh is built again
  CTX::instance()->meshChanged();
}

static void _getAdditionalNodesOnBoundary(GEntity *entity,
                                          std::vector<std::size_t> &nodeTags,
                                          std::vector<double> &coord,
                                          std::vector<double> &parametricCoord,
                                          bool parametric)
{
  std::vector<GFace *> f;
  std::vector<GEdge *> e;
  std::vector<GVertex *> v;
  if(entity->dim() > 2) f = entity->faces();
  if(entity->dim() > 1) e = entity->edges();
  if(entity->dim() > 0) v = entity->vertices();
  for(auto it = f.begin(); it != f.end(); it++) {
    GFace *gf = *it;
    for(std::size_t j = 0; j < gf->mesh_vertices.size(); j++) {
      MVertex *v = gf->mesh_vertices[j];
      nodeTags.push_back(v->getNum());
      coord.push_back(v->x());
      coord.push_back(v->y());
      coord.push_back(v->z());
    }
  }
  for(auto it = e.begin(); it != e.end(); it++) {
    GEdge *ge = *it;
    for(std::size_t j = 0; j < ge->mesh_vertices.size(); j++) {
      MVertex *v = ge->mesh_vertices[j];
      nodeTags.push_back(v->getNum());
      coord.push_back(v->x());
      coord.push_back(v->y());
      coord.push_back(v->z());
      if(entity->dim() == 2 && parametric) {
        SPoint2 param;
        if(!reparamMeshVertexOnFace(v, (GFace *)entity, param, true, false))
          Msg::Warning("Failed to compute parameters of node %d on surface %d",
                       v->getNum(), entity->tag());
        parametricCoord.push_back(param.x());
        parametricCoord.push_back(param.y());
      }
    }
  }
  for(auto it = v.begin(); it != v.end(); it++) {
    GVertex *gv = *it;
    for(std::size_t j = 0; j < gv->mesh_vertices.size(); j++) {
      MVertex *v = gv->mesh_vertices[j];
      nodeTags.push_back(v->getNum());
      coord.push_back(v->x());
      coord.push_back(v->y());
      coord.push_back(v->z());
      if(entity->dim() == 2 && parametric) {
        SPoint2 param;
        if(!reparamMeshVertexOnFace(v, (GFace *)entity, param, true, false))
          Msg::Warning("Failed to compute parameters of node %d on surface %d",
                       v->getNum(), entity->tag());
        parametricCoord.push_back(param.x());
        parametricCoord.push_back(param.y());
      }
      else if(entity->dim() == 1 && parametric) {
        double param;
        if(!reparamMeshVertexOnEdge(v, (GEdge *)entity, param))
          Msg::Warning("Failed to compute parameters of node %d on curve %d",
                       v->getNum(), entity->tag());
        parametricCoord.push_back(param);
      }
    }
  }
}

GMSH_API void gmsh::model::mesh::getNodes(std::vector<std::size_t> &nodeTags,
                                          std::vector<double> &coord,
                                          std::vector<double> &parametricCoord,
                                          const int dim, const int tag,
                                          const bool includeBoundary,
                                          const bool returnParametricCoord)
{
  if(!_checkInit()) return;
  nodeTags.clear();
  coord.clear();
  parametricCoord.clear();
  std::vector<GEntity *> entities;
  if(dim >= 0 && tag >= 0) {
    GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    entities.push_back(ge);
  }
  else {
    GModel::current()->getEntities(entities, dim);
  }
  std::size_t numNodes = 0;
  for(auto ge : entities) numNodes += ge->mesh_vertices.size();
  nodeTags.reserve(numNodes);
  coord.reserve(numNodes * 3);
  if(dim > 0 && returnParametricCoord) parametricCoord.reserve(numNodes * dim);

  for(auto ge : entities) {
    for(auto v : ge->mesh_vertices) {
      nodeTags.push_back(v->getNum());
      coord.push_back(v->x());
      coord.push_back(v->y());
      coord.push_back(v->z());
      if(dim > 0 && returnParametricCoord) {
        double par;
        for(int k = 0; k < dim; k++) {
          if(v->getParameter(k, par)) parametricCoord.push_back(par);
        }
      }
    }
    if(includeBoundary)
      _getAdditionalNodesOnBoundary(ge, nodeTags, coord, parametricCoord,
                                    dim > 0 && returnParametricCoord);
  }
}

// The hexahedra of a region by type, while there are THex (hexahedra with
// split faces, 50 types of the family TYPE_HEX, see MTHexahedron.h), which mix
// with the hexahedra of type MSH_HEX_8 in GRegion::hexahedra: picked in one
// pass over the hexahedra of the region, kept as long as the elements are not
// deleted or replaced (the stamp of GModel::destroyMeshCaches()), no THex is
// made, deleted or changed (MTHexahedron::getStamp()) and the number of
// hexahedra of the region does not change
typedef std::map<int, std::shared_ptr<const std::vector<MElement *>>>
  _HexahedraByType;
static _HexahedraByType _getHexahedraByType(GRegion *gr)
{
  struct Index {
    std::size_t size;
    MHexahedron *const *data;
    _HexahedraByType byType;
  };
  static std::mutex mutex;
  static int meshStamp = -1;
  static std::size_t thexStamp = 0;
  static std::map<GRegion *, Index> indices;
  std::lock_guard<std::mutex> lock(mutex);
  if(meshStamp != CTX::instance()->meshElementsStamp ||
     thexStamp != MTHexahedron::getStamp()) {
    indices.clear();
    meshStamp = CTX::instance()->meshElementsStamp;
    thexStamp = MTHexahedron::getStamp();
  }
  auto it = indices.find(gr);
  if(it != indices.end() && it->second.size == gr->hexahedra.size() &&
     it->second.data == gr->hexahedra.data())
    return it->second.byType;
  std::map<int, std::vector<MElement *>> byType;
  for(MHexahedron *h : gr->hexahedra) byType[h->getTypeForMSH()].push_back(h);
  Index &index = indices[gr];
  index.size = gr->hexahedra.size();
  index.data = gr->hexahedra.data();
  index.byType.clear();
  for(auto &t : byType)
    index.byType[t.first] =
      std::make_shared<const std::vector<MElement *>>(std::move(t.second));
  return index.byType;
}

// The elements of type elementType of an entity, by index: all its elements of
// the family (TYPE_*) of elementType, as an entity holds its elements by
// family, all of one type, except for the hexahedra while there are THex (see
// _getHexahedraByType())
class _ElementsByType {
private:
  GEntity *_ge;
  int _familyType;
  std::shared_ptr<const std::vector<MElement *>> _picked;

public:
  _ElementsByType(GEntity *ge, int elementType)
    : _ge(ge), _familyType(ElementType::getParentType(elementType))
  {
    if(_familyType != TYPE_HEX || !MTHexahedron::getNumInstances() ||
       ge->dim() != 3)
      return;
    _HexahedraByType byType = _getHexahedraByType(static_cast<GRegion *>(ge));
    auto it = byType.find(elementType);
    _picked = (it != byType.end()) ?
                it->second :
                std::make_shared<const std::vector<MElement *>>();
  }
  std::size_t size() const
  {
    return _picked ? _picked->size() :
                     _ge->getNumMeshElementsByType(_familyType);
  }
  MElement *operator[](std::size_t j) const
  {
    return _picked ? (*_picked)[j] : _ge->getMeshElementByType(_familyType, j);
  }
};

// those of a list of entities
static std::vector<_ElementsByType>
_getElementsByType(const std::vector<GEntity *> &entities, int elementType)
{
  std::vector<_ElementsByType> elements;
  elements.reserve(entities.size());
  for(GEntity *ge : entities) elements.emplace_back(ge, elementType);
  return elements;
}

GMSH_API void gmsh::model::mesh::getNodesByElementType(
  const int elementType, std::vector<std::size_t> &nodeTags,
  std::vector<double> &coord, std::vector<double> &parametricCoord,
  const int tag, const bool returnParametricCoord)
{
  if(!_checkInit()) return;
  nodeTags.clear();
  coord.clear();
  parametricCoord.clear();
  std::vector<GEntity *> entities;
  int dim = ElementType::getDimension(elementType);
  if(dim >= 0 && tag >= 0) {
    GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    entities.push_back(ge);
  }
  else {
    GModel::current()->getEntities(entities, dim);
  }

  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  int numNodesByElements = ElementType::getNumVertices(elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); ++i) {
    numElements += elements[i].size();
  }
  std::size_t numNodes = numElements * numNodesByElements;

  nodeTags.reserve(numNodes);
  coord.reserve(numNodes * 3);
  if(returnParametricCoord) { parametricCoord.reserve(numNodes * 3); }

  for(std::size_t i = 0; i < entities.size(); i++) {
    for(std::size_t j = 0; j < elements[i].size(); j++) {
      MElement *e = elements[i][j];
      for(std::size_t k = 0; k < e->getNumVertices(); ++k) {
        MVertex *v = e->getVertex(k);
        nodeTags.push_back(v->getNum());
        coord.push_back(v->x());
        coord.push_back(v->y());
        coord.push_back(v->z());
        if(dim > 0 && returnParametricCoord) {
          double par;
          for(int k = 0; k < dim; k++) {
            if(v->getParameter(k, par)) parametricCoord.push_back(par);
          }
        }
      }
    }
  }
}

GMSH_API void gmsh::model::mesh::getNode(const std::size_t nodeTag,
                                         std::vector<double> &coord,
                                         std::vector<double> &parametricCoord,
                                         int &dim, int &tag)
{
  if(!_checkInit()) return;
  coord.clear();
  parametricCoord.clear();
  dim = tag = -1;
  MVertex *v = GModel::current()->getMeshVertexByTag(nodeTag);
  if(!v) {
    Msg::Error("Unknown node %d", nodeTag);
    return;
  }
  coord.resize(3);
  coord[0] = v->x();
  coord[1] = v->y();
  coord[2] = v->z();
  parametricCoord.reserve(2);
  double u;
  if(v->getParameter(0, u)) parametricCoord.push_back(u);
  if(v->getParameter(1, u)) parametricCoord.push_back(u);
  if(v->onWhat()) {
    dim = v->onWhat()->dim();
    tag = v->onWhat()->tag();
  }
  else {
    Msg::Warning("Node %d is not classified on any entity", nodeTag);
  }
}

GMSH_API void
gmsh::model::mesh::setNode(const std::size_t nodeTag,
                           const std::vector<double> &coord,
                           const std::vector<double> &parametricCoord)
{
  if(!_checkInit()) return;
  MVertex *v = GModel::current()->getMeshVertexByTag(nodeTag);
  if(!v) {
    Msg::Error("Unknown node %d", nodeTag);
    return;
  }
  if(coord.size() < 3) {
    Msg::Error("Less than three coordinates provided for node %d", nodeTag);
    return;
  }
  v->setXYZ(coord[0], coord[1], coord[2]);
  if(parametricCoord.size() >= 1) v->setParameter(0, parametricCoord[0]);
  if(parametricCoord.size() >= 2) v->setParameter(1, parametricCoord[1]);
  // the node moved: what is drawn of the mesh is built again
  CTX::instance()->meshChanged();
}

GMSH_API void
gmsh::model::mesh::setNodes(const std::vector<std::size_t> &nodeTags,
                            const std::vector<double> &coord,
                            const std::vector<double> &parametricCoord,
                            const int dim, const int tag)
{
  if(!_checkInit()) return;
  if(coord.size() != 3 * nodeTags.size()) {
    Msg::Error("Wrong number of coordinates (%d, expected 3 x %d)",
               coord.size(), nodeTags.size());
    return;
  }
  // The nodes are designated by tag, so `dim' and `tag' do not select
  // anything: they state which entity the nodes are classified on, which is
  // what gives `parametricCoord' its meaning. Without them the parametric
  // dimension would vary from node to node and a flat array could not
  // express it, hence the restriction below.
  std::size_t numPar = 0;
  if(dim < 0) {
    if(parametricCoord.size()) {
      Msg::Error("Parametric coordinates require an entity dimension");
      return;
    }
  }
  else if(parametricCoord.size()) {
    if(parametricCoord.size() != (std::size_t)dim * nodeTags.size()) {
      Msg::Error("Wrong number of parametric coordinates (%d, expected 0 or "
                 "%d x %d)", parametricCoord.size(), dim, nodeTags.size());
      return;
    }
    numPar = dim;
  }
  GModel *m = GModel::current();
  for(std::size_t i = 0; i < nodeTags.size(); i++) {
    MVertex *v = m->getMeshVertexByTag(nodeTags[i]);
    if(!v) {
      Msg::Error("Unknown node %d", nodeTags[i]);
      return;
    }
    if(dim >= 0) {
      GEntity *ge = v->onWhat();
      if(!ge || ge->dim() != dim || (tag >= 0 && ge->tag() != tag)) {
        Msg::Error("Node %d is not classified on entity of dimension %d",
                   nodeTags[i], dim);
        return;
      }
    }
    v->setXYZ(coord[3 * i], coord[3 * i + 1], coord[3 * i + 2]);
    for(std::size_t j = 0; j < numPar; j++)
      v->setParameter(j, parametricCoord[numPar * i + j]);
  }
  // the nodes moved: what is drawn of the mesh is built again
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::rebuildNodeCache(bool onlyIfNecessary)
{
  if(!_checkInit()) return;
  GModel::current()->rebuildMeshVertexCache(onlyIfNecessary);
}

GMSH_API void gmsh::model::mesh::rebuildElementCache(bool onlyIfNecessary)
{
  if(!_checkInit()) return;
  GModel::current()->rebuildMeshElementCache(onlyIfNecessary);
}

GMSH_API void
gmsh::model::mesh::getNodesForPhysicalGroup(const int dim, const int tag,
                                            std::vector<std::size_t> &nodeTags,
                                            std::vector<double> &coord)
{
  if(!_checkInit()) return;
  nodeTags.clear();
  coord.clear();
  std::vector<MVertex *> v;
  GModel::current()->getMeshVerticesForPhysicalGroup(dim, tag, v);
  if(v.empty()) return;
  nodeTags.resize(v.size());
  coord.resize(v.size() * 3);
  for(std::size_t i = 0; i < v.size(); i++) {
    nodeTags[i] = v[i]->getNum();
    coord[3 * i + 0] = v[i]->x();
    coord[3 * i + 1] = v[i]->y();
    coord[3 * i + 2] = v[i]->z();
  }
}

GMSH_API void gmsh::model::mesh::getMaxNodeTag(std::size_t &maxTag)
{
  if(!_checkInit()) return;
  maxTag = GModel::current()->getMaxVertexNumber();
}

// explicit node or element tags must be strictly positive: a tag 0 would be
// replaced by a new tag, possibly one given to another node or element
static bool _checkTags(const std::vector<std::size_t> &tags, const char *what)
{
  for(auto t : tags) {
    if(!t) {
      Msg::Error("%s tags must be strictly positive (tag 0 given)", what);
      return false;
    }
  }
  return true;
}

GMSH_API void gmsh::model::mesh::addNodes(
  const int dim, const int tag, const std::vector<std::size_t> &nodeTags,
  const std::vector<double> &coord, const std::vector<double> &parametricCoord)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  int numNodeTags = nodeTags.size(), numNodes = nodeTags.size();
  if(!numNodeTags) { // this is allowed: we will assign new tags
    numNodes = coord.size() / 3;
  }
  if((int)coord.size() != 3 * numNodes) {
    Msg::Error("Wrong number of coordinates");
    return;
  }
  bool param = false;
  if(parametricCoord.size()) {
    if((int)parametricCoord.size() != dim * numNodes) {
      Msg::Error("Wrong number of parametric coordinates");
      return;
    }
    param = true;
  }
  if(!_checkTags(nodeTags, "Node")) return;
  for(int i = 0; i < numNodes; i++) {
    std::size_t tag = (numNodeTags ? nodeTags[i] : 0); // 0 = automatic tag
    double x = coord[3 * i];
    double y = coord[3 * i + 1];
    double z = coord[3 * i + 2];
    MVertex *vv = nullptr;
    if(param && dim == 1) {
      double u = parametricCoord[i];
      vv = new MEdgeVertex(x, y, z, ge, u, tag);
    }
    else if(param && dim == 2) {
      double u = parametricCoord[2 * i];
      double v = parametricCoord[2 * i + 1];
      vv = new MFaceVertex(x, y, z, ge, u, v, tag);
    }
    else
      vv = new MVertex(x, y, z, ge, tag);
    ge->mesh_vertices.push_back(vv);
  }
  GModel::current()->destroyMeshCaches();
}

GMSH_API void gmsh::model::mesh::reclassifyNodes()
{
  if(!_checkInit()) return;
  GModel::current()->pruneMeshVertexAssociations();
  // the nodes changed entity, whose colours and labels they take: what is
  // drawn of the mesh is built again
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::relocateNodes(const int dim, const int tag,
                                               const std::vector<double> &min,
                                               const std::vector<double> &max)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  if(dim >= 0 && tag >= 0) {
    GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    entities.push_back(ge);
  }
  else {
    GModel::current()->getEntities(entities, dim);
  }
  for(std::size_t i = 0; i < entities.size(); i++)
    entities[i]->relocateMeshVertices(min, max);
  // the nodes moved: what is drawn of the mesh is built again
  CTX::instance()->meshChanged();
}

static void
_getEntitiesForElementTypes(int dim, int tag,
                            std::map<int, std::vector<GEntity *>> &typeEnt,
                            std::vector<GEntity *> *allEntities = nullptr)
{
  std::vector<GEntity *> entities;
  if(dim >= 0 && tag >= 0) {
    GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    entities.push_back(ge);
  }
  else {
    GModel::current()->getEntities(entities, dim);
  }
  for(std::size_t i = 0; i < entities.size(); i++) {
    GEntity *ge = entities[i];
    switch(ge->dim()) {
    case 0: {
      GVertex *v = static_cast<GVertex *>(ge);
      if(v->points.size())
        typeEnt[v->points.front()->getTypeForMSH()].push_back(ge);
      break;
    }
    case 1: {
      GEdge *e = static_cast<GEdge *>(ge);
      if(e->lines.size())
        typeEnt[e->lines.front()->getTypeForMSH()].push_back(ge);
      break;
    }
    case 2: {
      GFace *f = static_cast<GFace *>(ge);
      if(f->triangles.size())
        typeEnt[f->triangles.front()->getTypeForMSH()].push_back(ge);
      if(f->quadrangles.size())
        typeEnt[f->quadrangles.front()->getTypeForMSH()].push_back(ge);
      if(f->polygons.size())
        typeEnt[f->polygons.front()->getTypeForMSH()].push_back(ge);
      break;
    }
    case 3: {
      GRegion *r = static_cast<GRegion *>(ge);
      if(r->tetrahedra.size())
        typeEnt[r->tetrahedra.front()->getTypeForMSH()].push_back(ge);
      if(r->hexahedra.size()) {
        if(MTHexahedron::getNumInstances()) {
          // the hexahedra of a region can be of several types: MSH_HEX_8
          // and the 50 types of THex (hexahedra with split faces)
          for(auto &t : _getHexahedraByType(r)) typeEnt[t.first].push_back(ge);
        }
        else
          typeEnt[r->hexahedra.front()->getTypeForMSH()].push_back(ge);
      }
      if(r->prisms.size())
        typeEnt[r->prisms.front()->getTypeForMSH()].push_back(ge);
      if(r->pyramids.size())
        typeEnt[r->pyramids.front()->getTypeForMSH()].push_back(ge);
      if(r->trihedra.size())
        typeEnt[r->trihedra.front()->getTypeForMSH()].push_back(ge);
      if(r->polyhedra.size())
        typeEnt[r->polyhedra.front()->getTypeForMSH()].push_back(ge);
      break;
    }
    }
  }
  if(allEntities) *allEntities = entities;
}

GMSH_API void gmsh::model::mesh::getElements(
  std::vector<int> &elementTypes,
  std::vector<std::vector<std::size_t>> &elementTags,
  std::vector<std::vector<std::size_t>> &nodeTags, const int dim, const int tag)
{
  if(!_checkInit()) return;
  elementTypes.clear();
  elementTags.clear();
  nodeTags.clear();
  std::map<int, std::vector<GEntity *>> typeEnt;
  std::vector<GEntity *> entities;
  _getEntitiesForElementTypes(dim, tag, typeEnt, &entities);
  std::vector<int> index(MSH_MAX_NUM + 1, -1);
  for(auto it = typeEnt.begin(); it != typeEnt.end(); it++) {
    index[it->first] = (int)elementTypes.size();
    elementTypes.push_back(it->first);
  }
  elementTags.resize(elementTypes.size());
  nodeTags.resize(elementTypes.size());
  // one pass over the elements of the entities, each to the list of its type
  // (in the order of the entities, as in typeEnt): a region can have up to 51
  // types of hexahedra (see MTHexahedron.h)
  for(GEntity *ge : entities) {
    for(std::size_t j = 0; j < ge->getNumMeshElements(); j++) {
      MElement *e = ge->getMeshElement(j);
      const int type = e->getTypeForMSH();
      const int i = (type >= 0 && type <= MSH_MAX_NUM) ? index[type] : -1;
      if(i < 0) continue;
      elementTags[i].push_back(e->getNum());
      for(std::size_t k = 0; k < e->getNumVertices(); k++) {
        nodeTags[i].push_back(e->getVertex(k)->getNum());
      }
    }
  }
}

GMSH_API void gmsh::model::mesh::getElement(const std::size_t elementTag,
                                            int &elementType,
                                            std::vector<std::size_t> &nodeTags,
                                            int &dim, int &tag)
{
  if(!_checkInit()) return;
  nodeTags.clear();
  elementType = dim = tag = -1;
  int entityTag;
  MElement *e = GModel::current()->getMeshElementByTag(elementTag, entityTag);
  if(!e) {
    Msg::Error("Unknown element %zu", elementTag);
    return;
  }
  elementType = e->getTypeForMSH();
  nodeTags.clear();
  for(std::size_t i = 0; i < e->getNumVertices(); i++) {
    MVertex *v = e->getVertex(i);
    if(!v) {
      Msg::Error("Unknown node in element %d", elementTag);
      return;
    }
    nodeTags.push_back(v->getNum());
  }
  dim = e->getDim();
  tag = entityTag;
}

GMSH_API void gmsh::model::mesh::getElementByCoordinates(
  const double x, const double y, const double z, std::size_t &elementTag,
  int &elementType, std::vector<std::size_t> &nodeTags, double &u, double &v,
  double &w, const int dim, const bool strict)
{
  if(!_checkInit()) return;
  nodeTags.clear();
  elementTag = 0;
  elementType = -1;
  u = v = w = 0.;
  SPoint3 xyz(x, y, z), uvw;
  MElement *e = GModel::current()->getMeshElementByCoord(xyz, uvw, dim, strict);
  if(!e) {
    elementTag = 0;
    elementType = 0;
    u = v = w = 0.;
    Msg::Error("No element found at (%g, %g, %g)", x, y, z);
    return;
  }
  elementTag = e->getNum();
  elementType = e->getTypeForMSH();
  for(std::size_t i = 0; i < e->getNumVertices(); i++) {
    MVertex *v = e->getVertex(i);
    if(!v) {
      Msg::Error("Unknown node in element %d", elementTag);
      return;
    }
    nodeTags.push_back(v->getNum());
  }
  u = uvw.x();
  v = uvw.y();
  w = uvw.z();
}

GMSH_API void gmsh::model::mesh::getElementsByCoordinates(
  const double x, const double y, const double z,
  std::vector<std::size_t> &elementTags, const int dim, const bool strict)
{
  if(!_checkInit()) return;
  SPoint3 xyz(x, y, z), uvw;
  elementTags.clear();
  std::vector<MElement *> e =
    GModel::current()->getMeshElementsByCoord(xyz, dim, strict);
  if(e.empty()) {
    Msg::Error("No element found at (%g, %g, %g)", x, y, z);
    return;
  }
  for(std::size_t i = 0; i < e.size(); i++) {
    elementTags.push_back(e[i]->getNum());
  }
}

GMSH_API void gmsh::model::mesh::getLocalCoordinatesInElement(
  const std::size_t elementTag, const double x, const double y, const double z,
  double &u, double &v, double &w)
{
  if(!_checkInit()) return;
  MElement *e = GModel::current()->getMeshElementByTag(elementTag);
  if(!e) {
    u = v = w = 0.;
    Msg::Error("Unknown element %zu", elementTag);
    return;
  }
  double xyz[3] = {x, y, z}, uvw[3];
  e->xyz2uvw(xyz, uvw);
  u = uvw[0];
  v = uvw[1];
  w = uvw[2];
}

template <class T>
static void _addElements(int dim, int tag, const std::vector<MElement *> &src,
                         std::vector<T *> &dst)
{
  for(std::size_t i = 0; i < src.size(); i++)
    dst.push_back(static_cast<T *>(src[i]));
}

static void _addElements(int dim, int tag, GEntity *ge, int type,
                         const std::vector<std::size_t> &elementTags,
                         const std::vector<std::size_t> &nodeTags)
{
  unsigned int numNodesPerEle = MElement::getInfoMSH(type);
  if(type == MSH_POLYG_ || type == MSH_POLYH_) {
    Msg::Error("Use addPolygons() or addPolyhedra() to add polytopes");
    return;
  }
  if(!numNodesPerEle) return;
  std::size_t numEleTags = elementTags.size();
  std::size_t numEle = numEleTags;
  if(!numEle) { numEle = nodeTags.size() / numNodesPerEle; }
  if(!numEle) return;
  if(numEle * numNodesPerEle != nodeTags.size()) {
    Msg::Error("Wrong number of node tags for element type %d", type);
    return;
  }
  if(!_checkTags(elementTags, "Element")) return;
  std::vector<MElement *> elements(numEle);
  std::vector<MVertex *> nodes(numNodesPerEle);
  for(std::size_t j = 0; j < numEle; j++) {
    std::size_t etag = (numEleTags ? elementTags[j] : 0); // 0 = automatic tag
    MElementFactory f;
    for(std::size_t k = 0; k < numNodesPerEle; k++) {
      std::size_t vtag = nodeTags[numNodesPerEle * j + k];
      // this will rebuild the node cache if necessary
      nodes[k] = GModel::current()->getMeshVertexByTag(vtag);
      if(!nodes[k]) {
        Msg::Error("Unknown node %d", vtag);
        return;
      }
    }
    elements[j] = f.create(type, nodes, etag);
  }
  bool ok = true;
  switch(dim) {
  case 0:
    if(elements[0]->getType() == TYPE_PNT)
      _addElements(dim, tag, elements, static_cast<GVertex *>(ge)->points);
    else
      ok = false;
    break;
  case 1:
    if(elements[0]->getType() == TYPE_LIN)
      _addElements(dim, tag, elements, static_cast<GEdge *>(ge)->lines);
    else
      ok = false;
    break;
  case 2:
    if(elements[0]->getType() == TYPE_TRI)
      _addElements(dim, tag, elements, static_cast<GFace *>(ge)->triangles);
    else if(elements[0]->getType() == TYPE_QUA)
      _addElements(dim, tag, elements, static_cast<GFace *>(ge)->quadrangles);
    else
      ok = false;
    break;
  case 3:
    if(elements[0]->getType() == TYPE_TET)
      _addElements(dim, tag, elements, static_cast<GRegion *>(ge)->tetrahedra);
    else if(elements[0]->getType() == TYPE_HEX)
      _addElements(dim, tag, elements, static_cast<GRegion *>(ge)->hexahedra);
    else if(elements[0]->getType() == TYPE_PRI)
      _addElements(dim, tag, elements, static_cast<GRegion *>(ge)->prisms);
    else if(elements[0]->getType() == TYPE_PYR)
      _addElements(dim, tag, elements, static_cast<GRegion *>(ge)->pyramids);
    else if(elements[0]->getType() == TYPE_TRIH)
      _addElements(dim, tag, elements, static_cast<GRegion *>(ge)->trihedra);
    else
      ok = false;
    break;
  }
  if(!ok)
    Msg::Error("Wrong type of element for %s",
               _getEntityName(dim, tag).c_str());
}

GMSH_API void gmsh::model::mesh::getMaxElementTag(std::size_t &maxTag)
{
  if(!_checkInit()) return;
  maxTag = GModel::current()->getMaxElementNumber();
}

GMSH_API void gmsh::model::mesh::addElements(
  const int dim, const int tag, const std::vector<int> &elementTypes,
  const std::vector<std::vector<std::size_t>> &elementTags,
  const std::vector<std::vector<std::size_t>> &nodeTags)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(elementTypes.size() != elementTags.size()) {
    Msg::Error("Wrong number of element tags");
    return;
  }
  if(elementTypes.size() != nodeTags.size()) {
    Msg::Error("Wrong number of node tags");
    return;
  }

  for(std::size_t i = 0; i < elementTypes.size(); i++)
    _addElements(dim, tag, ge, elementTypes[i], elementTags[i], nodeTags[i]);
  ge->deleteVertexArrays();
  GModel::current()->destroyMeshCaches(true); // nodes are unchanged
  CTX::instance()->meshChanged();
}

GMSH_API void gmsh::model::mesh::addElementsByType(
  const int tag, const int elementType,
  const std::vector<std::size_t> &elementTags,
  const std::vector<std::size_t> &nodeTags)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  _addElements(dim, tag, ge, elementType, elementTags, nodeTags);
  ge->deleteVertexArrays();
  GModel::current()->destroyMeshCaches(true); // nodes are unchanged
  CTX::instance()->meshChanged();
}

// the polytopes of the given type (34 or 35) classified on the entity of tag
// `tag', or on all the entities if tag < 0
static void _getPolytopes(int elementType, int tag,
                          std::vector<MElement *> &elements)
{
  elements.clear();
  int dim = ElementType::getDimension(elementType);
  int familyType = ElementType::getParentType(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  for(auto ge : typeEnt[elementType])
    for(std::size_t j = 0; j < ge->getNumMeshElementsByType(familyType); j++)
      elements.push_back(ge->getMeshElementByType(familyType, j));
}

static bool _getNodes(const std::vector<std::size_t> &nodeTags,
                      std::size_t begin, std::size_t n,
                      std::vector<MVertex *> &nodes)
{
  nodes.resize(n);
  for(std::size_t k = 0; k < n; k++) {
    nodes[k] = GModel::current()->getMeshVertexByTag(nodeTags[begin + k]);
    if(!nodes[k]) {
      Msg::Error("Unknown node %zu", nodeTags[begin + k]);
      return false;
    }
  }
  return true;
}

GMSH_API void gmsh::model::mesh::addPolygons(
  const int tag, const std::vector<std::size_t> &elementTags,
  const std::vector<std::size_t> &nodeTags, const std::vector<int> &numNodes)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(2, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(2, tag).c_str());
    return;
  }
  std::size_t n = 0;
  for(auto m : numNodes) {
    if(m < 3) {
      Msg::Error("A polygon needs at least 3 nodes");
      return;
    }
    n += m;
  }
  if(n != nodeTags.size() ||
     (!elementTags.empty() && elementTags.size() != numNodes.size())) {
    Msg::Error("Wrong number of node tags or element tags for polygons");
    return;
  }
  if(!_checkTags(elementTags, "Element")) return;
  std::vector<MElement *> elements;
  std::vector<MVertex *> nodes;
  std::size_t idx = 0;
  for(std::size_t i = 0; i < numNodes.size(); i++) {
    if(!_getNodes(nodeTags, idx, numNodes[i], nodes)) {
      for(auto e : elements) delete e;
      return;
    }
    idx += numNodes[i];
    elements.push_back(
      new MPolygon(nodes, elementTags.empty() ? 0 : elementTags[i]));
  }
  _addElements(2, tag, elements, static_cast<GFace *>(ge)->polygons);
  GModel::current()->destroyMeshCaches();
}

GMSH_API void gmsh::model::mesh::getPolygons(
  std::vector<std::size_t> &elementTags, std::vector<std::size_t> &nodeTags,
  std::vector<int> &numNodes, const int tag)
{
  if(!_checkInit()) return;
  elementTags.clear();
  nodeTags.clear();
  numNodes.clear();
  std::vector<MElement *> elements;
  _getPolytopes(MSH_POLYG_, tag, elements);
  for(auto e : elements) {
    elementTags.push_back(e->getNum());
    numNodes.push_back((int)e->getNumPrimaryVertices());
    for(std::size_t k = 0; k < e->getNumPrimaryVertices(); k++)
      nodeTags.push_back(e->getVertex(k)->getNum());
  }
}

GMSH_API void gmsh::model::mesh::addPolyhedra(
  const int tag, const std::vector<std::size_t> &elementTags,
  const std::vector<int> &numFaces, const std::vector<int> &faceSizes,
  const std::vector<std::size_t> &nodeTags)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(3, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(3, tag).c_str());
    return;
  }
  std::size_t nf = 0, nn = 0;
  for(auto m : numFaces) {
    if(m < 4) {
      Msg::Error("A polyhedron needs at least 4 faces");
      return;
    }
    nf += m;
  }
  for(auto m : faceSizes) {
    if(m < 3) {
      Msg::Error("A face of a polyhedron needs at least 3 nodes");
      return;
    }
    nn += m;
  }
  if(nf != faceSizes.size() || nn != nodeTags.size() ||
     (!elementTags.empty() && elementTags.size() != numFaces.size())) {
    Msg::Error("Wrong number of face sizes, node tags or element tags for "
               "polyhedra");
    return;
  }
  if(!_checkTags(elementTags, "Element")) return;
  std::vector<MElement *> elements;
  std::vector<MVertex *> nodes;
  std::size_t face = 0, idx = 0;
  for(std::size_t i = 0; i < numFaces.size(); i++) {
    std::vector<int> offsets = {0};
    std::size_t n = 0;
    for(int j = 0; j < numFaces[i]; j++) {
      n += faceSizes[face + j];
      offsets.push_back((int)n);
    }
    face += numFaces[i];
    if(!_getNodes(nodeTags, idx, n, nodes)) {
      for(auto e : elements) delete e;
      return;
    }
    idx += n;
    MPolyhedron *p =
      new MPolyhedron(nodes, elementTags.empty() ? 0 : elementTags[i]);
    p->setPolygons(nodes, offsets);
    elements.push_back(p);
  }
  _addElements(3, tag, elements, static_cast<GRegion *>(ge)->polyhedra);
  GModel::current()->destroyMeshCaches();
}

GMSH_API void gmsh::model::mesh::getPolyhedra(
  std::vector<std::size_t> &elementTags, std::vector<int> &numFaces,
  std::vector<int> &faceSizes, std::vector<std::size_t> &nodeTags,
  const int tag)
{
  if(!_checkInit()) return;
  elementTags.clear();
  numFaces.clear();
  faceSizes.clear();
  nodeTags.clear();
  std::vector<MElement *> elements;
  _getPolytopes(MSH_POLYH_, tag, elements);
  for(auto e : elements) {
    MPolyhedron *p = static_cast<MPolyhedron *>(e);
    elementTags.push_back(p->getNum());
    numFaces.push_back(p->getNumPolygons());
    for(int j = 0; j < p->getNumPolygons(); j++) {
      faceSizes.push_back(p->getPolygonStart(j + 1) - p->getPolygonStart(j));
      for(int k = p->getPolygonStart(j); k < p->getPolygonStart(j + 1); k++)
        nodeTags.push_back(p->getPolygonVertex(k)->getNum());
    }
  }
}

GMSH_API void gmsh::model::mesh::getPolytopeSimplices(
  const int elementType, std::vector<std::size_t> &elementTags,
  std::vector<int> &numSimplices, std::vector<std::size_t> &nodeTags,
  std::vector<int> &given, const int tag)
{
  if(!_checkInit()) return;
  elementTags.clear();
  numSimplices.clear();
  nodeTags.clear();
  given.clear();
  if(elementType != MSH_POLYG_ && elementType != MSH_POLYH_) {
    Msg::Error("Element type %d is not a polytope", elementType);
    return;
  }
  std::vector<MElement *> elements;
  _getPolytopes(elementType, tag, elements);
  for(auto e : elements) {
    elementTags.push_back(e->getNum());
    if(elementType == MSH_POLYG_) {
      MPolygon *p = static_cast<MPolygon *>(e);
      numSimplices.push_back(p->getNumTriangles());
      given.push_back(p->hasGivenTriangles() ? 1 : 0);
      for(int i = 0; i < p->getNumTriangles(); i++) {
        MTriangle t = p->getTriangle(i);
        for(int k = 0; k < 3; k++) nodeTags.push_back(t.getVertex(k)->getNum());
      }
    }
    else {
      MPolyhedron *p = static_cast<MPolyhedron *>(e);
      numSimplices.push_back(p->getNumTetrahedra());
      given.push_back(p->hasGivenTetrahedra() ? 1 : 0);
      for(int i = 0; i < p->getNumTetrahedra(); i++) {
        MTetrahedron t = p->getTetrahedron(i);
        for(int k = 0; k < 4; k++) nodeTags.push_back(t.getVertex(k)->getNum());
      }
    }
  }
}

GMSH_API void gmsh::model::mesh::setPolytopeSimplices(
  const std::vector<std::size_t> &elementTags,
  const std::vector<int> &numSimplices,
  const std::vector<std::size_t> &nodeTags)
{
  if(!_checkInit()) return;
  if(elementTags.size() != numSimplices.size()) {
    Msg::Error("Wrong number of simplex counts for polytopes");
    return;
  }
  std::vector<MVertex *> nodes;
  // everything is checked first, so that an error leaves the mesh as it was
  for(int pass = 0; pass < 2; pass++) {
    std::size_t idx = 0;
    for(std::size_t i = 0; i < elementTags.size(); i++) {
      MElement *e = GModel::current()->getMeshElementByTag(elementTags[i]);
      if(!e) {
        Msg::Error("Unknown element %zu", elementTags[i]);
        return;
      }
      int k = (e->getType() == TYPE_POLYG) ? 3 :
              (e->getType() == TYPE_POLYH) ? 4 :
                                             0;
      if(!k) {
        Msg::Error("Element %zu is not a polytope", elementTags[i]);
        return;
      }
      if(numSimplices[i] < 0) {
        Msg::Error("Negative number of simplices for polytope %zu",
                   elementTags[i]);
        return;
      }
      std::size_t n = (std::size_t)numSimplices[i] * k;
      if(idx + n > nodeTags.size()) {
        Msg::Error("Not enough node tags for the simplices of the polytopes");
        return;
      }
      if(!_getNodes(nodeTags, idx, n, nodes)) return;
      idx += n;
      if(!pass) continue;
      if(e->getType() == TYPE_POLYG)
        static_cast<MPolygon *>(e)->setTriangles(nodes);
      else
        static_cast<MPolyhedron *>(e)->setTetrahedra(nodes);
    }
    if(pass && idx != nodeTags.size())
      Msg::Warning("Too many node tags for the simplices of the polytopes");
  }
  GModel::current()->destroyMeshCaches();
}

GMSH_API void gmsh::model::mesh::createPolytopeSimplices(
  const gmsh::vectorpair &dimTags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  if(dimTags.empty()) { GModel::current()->getEntities(entities); }
  else {
    for(auto dt : dimTags) {
      GEntity *ge = GModel::current()->getEntityByTag(dt.first, dt.second);
      if(!ge) {
        Msg::Error("%s does not exist",
                   _getEntityName(dt.first, dt.second).c_str());
        return;
      }
      entities.push_back(ge);
    }
  }
  for(auto ge : entities) {
    if(ge->dim() == 2)
      for(auto p : static_cast<GFace *>(ge)->polygons) p->createTriangles();
    else if(ge->dim() == 3)
      for(auto p : static_cast<GRegion *>(ge)->polyhedra)
        p->createTetrahedra();
  }
}

GMSH_API void gmsh::model::mesh::getElementTypes(std::vector<int> &elementTypes,
                                                 const int dim, const int tag)
{
  if(!_checkInit()) return;
  elementTypes.clear();
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  for(auto it = typeEnt.begin(); it != typeEnt.end(); it++) {
    elementTypes.push_back(it->first);
  }
}

GMSH_API int gmsh::model::mesh::getElementType(const std::string &family,
                                               const int order,
                                               const bool serendip)
{
  if(!_checkInit()) return -1;
  int familyType =
    (family == "Point" || family == "point")             ? TYPE_PNT :
    (family == "Line" || family == "line")               ? TYPE_LIN :
    (family == "Triangle" || family == "triangle")       ? TYPE_TRI :
    (family == "Quadrangle" || family == "quadrangle")   ? TYPE_QUA :
    (family == "Tetrahedron" || family == "tetrahedron") ? TYPE_TET :
    (family == "Pyramid" || family == "pyramid")         ? TYPE_PYR :
    (family == "Prism" || family == "prism")             ? TYPE_PRI :
    (family == "Hexahedron" || family == "hexahedron")   ? TYPE_HEX :
    (family == "Polygon" || family == "polygon")         ? TYPE_POLYG :
    (family == "Polyhedron" || family == "polyhedron")   ? TYPE_POLYH :
    (family == "Trihedron" || family == "trihedron")     ? TYPE_TRIH :
                                                           -1;
  return ElementType::getType(familyType, order, serendip);
}

GMSH_API void gmsh::model::mesh::getElementProperties(
  const int elementType, std::string &name, int &dim, int &order, int &numNodes,
  std::vector<double> &localNodeCoord, int &numPrimaryNodes)
{
  if(!_checkInit()) return;
  localNodeCoord.clear();
  const char *n;
  MElement::getInfoMSH(elementType, &n);
  name = n;
  int parentType = ElementType::getParentType(elementType);
  if(parentType == TYPE_POLYG || parentType == TYPE_POLYH) {
    // no reference element: the number of nodes varies from one element to
    // the other
    dim = ElementType::getDimension(elementType);
    order = 1;
    numNodes = numPrimaryNodes = -1;
    return;
  }
  if(parentType == TYPE_TRIH) {
    // no basis: a trihedron only links a quadrangle to two triangles
    dim = 3;
    order = 1;
    numNodes = numPrimaryNodes = 4;
    return;
  }
  nodalBasis *basis = nullptr;
  if(THex::isTHex(elementType))
    basis = new THexBasis(elementType);
  else if(parentType == TYPE_PYR)
    basis = new pyramidalBasis(elementType);
  else
    basis = new polynomialBasis(elementType);
  dim = basis->dimension;
  order = basis->order;
  numNodes = basis->points.size1();
  numPrimaryNodes =
    ElementType::getNumVertices(ElementType::getPrimaryType(elementType));
  if(numNodes != ElementType::getNumVertices(elementType)) {
    Msg::Error("Size of basis incompatible with element type");
    delete basis;
    return;
  }
  for(int i = 0; i < basis->points.size1(); i++)
    for(int j = 0; j < basis->points.size2(); j++)
      localNodeCoord.push_back(basis->points(i, j));
  delete basis;
}

// the number of nodes of all the elements of type elementType in entities: for
// polytopes, whose number of nodes varies, nodeOffsets holds the prefix sums
static std::size_t _numNodesByType(int elementType, int familyType,
                                   const std::vector<GEntity *> &entities,
                                   std::size_t numElements,
                                   std::vector<std::size_t> &nodeOffsets)
{
  nodeOffsets.clear();
  if(familyType != TYPE_POLYG && familyType != TYPE_POLYH)
    return numElements * ElementType::getNumVertices(elementType);
  nodeOffsets.reserve(numElements + 1);
  nodeOffsets.push_back(0);
  for(std::size_t i = 0; i < entities.size(); i++) {
    GEntity *ge = entities[i];
    for(std::size_t j = 0; j < ge->getNumMeshElementsByType(familyType); j++)
      nodeOffsets.push_back(
        nodeOffsets.back() +
        ge->getMeshElementByType(familyType, j)->getNumVertices());
  }
  return nodeOffsets.back();
}

GMSH_API void gmsh::model::mesh::getElementsByType(
  const int elementType, std::vector<std::size_t> &elementTags,
  std::vector<std::size_t> &nodeTags, const int tag, const std::size_t task,
  const std::size_t numTasks)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  int familyType = ElementType::getParentType(elementType);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  const int numNodes = ElementType::getNumVertices(elementType);
  std::vector<std::size_t> nodeOffsets;
  std::size_t numNodesTotal = _numNodesByType(elementType, familyType, entities,
                                              numElements, nodeOffsets);
  if(!numTasks) {
    Msg::Error("Number of tasks should be > 0");
    return;
  }
  // check arrays
  bool haveElementTags = !elementTags.empty();
  bool haveNodeTags = !nodeTags.empty();
  if((!haveElementTags && !haveNodeTags) ||
     (haveElementTags && (elementTags.size() != numElements)) ||
     (haveNodeTags && (nodeTags.size() != numNodesTotal))) {
    if(numTasks > 1)
      Msg::Warning("ElementTags and nodeTags should be preallocated "
                   "if numTasks > 1");
    haveElementTags = haveNodeTags = true;
    preallocateElementsByType(elementType, haveElementTags, haveNodeTags,
                              elementTags, nodeTags, tag);
  }
  const std::size_t begin = (task * numElements) / numTasks;
  const std::size_t end = ((task + 1) * numElements) / numTasks;
  size_t o = 0;
  size_t idx = nodeOffsets.empty() ? begin * numNodes : nodeOffsets[begin];
  for(std::size_t i = 0; i < entities.size(); i++) {
    for(std::size_t j = 0; j < elements[i].size(); j++) {
      if(o >= begin && o < end) {
        MElement *e = elements[i][j];
        if(haveElementTags) elementTags[o] = e->getNum();
        if(haveNodeTags) {
          for(std::size_t k = 0; k < e->getNumVertices(); k++) {
            nodeTags[idx++] = e->getVertex(k)->getNum();
          }
        }
      }
      o++;
    }
  }
}

GMSH_API void gmsh::model::mesh::preallocateElementsByType(
  const int elementType, const bool elementTag, const bool nodeTag,
  std::vector<std::size_t> &elementTags, std::vector<std::size_t> &nodeTags,
  const int tag)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  int familyType = ElementType::getParentType(elementType);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  std::vector<std::size_t> nodeOffsets;
  std::size_t numNodesTotal = _numNodesByType(elementType, familyType, entities,
                                              numElements, nodeOffsets);
  if(!numElements) return;
  if(elementTag) {
    elementTags.clear();
    elementTags.resize(numElements, 0);
  }
  if(nodeTag) {
    nodeTags.clear();
    nodeTags.resize(numNodesTotal, 0);
  }
}

GMSH_API void gmsh::model::mesh::getElementQualities(
  const std::vector<std::size_t> &elementTags,
  std::vector<double> &elementQualities, const std::string &qualityName,
  const std::size_t task, const std::size_t numTasks)
{
  if(!_checkInit()) return;

  if(!numTasks) {
    Msg::Error("Number of tasks should be > 0");
    return;
  }

  std::size_t numElements = elementTags.size();
  bool haveElementQualities = elementQualities.size();
  if(!haveElementQualities ||
     (haveElementQualities && (elementQualities.size() < numElements))) {
    if(numTasks > 1)
      Msg::Warning("elementQualities should be preallocated "
                   "if numTasks > 1");
    haveElementQualities = true;
    elementQualities.clear();
    elementQualities.resize(numElements, 0.);
  }

  const std::size_t begin = (task * numElements) / numTasks;
  const std::size_t end = ((task + 1) * numElements) / numTasks;
  for(size_t k = begin; k < end; k++) {
    MElement *e = GModel::current()->getMeshElementByTag(elementTags[k]);
    if(!e) {
      Msg::Error("Unknown element %zu", elementTags[k]);
      elementQualities[k] = 0.;
      continue;
    }
    if(qualityName == "minSICN") {
      elementQualities[k] = e->minSICNShapeMeasure();
    }
    else if(qualityName == "minSIGE") {
      elementQualities[k] = e->minSIGEShapeMeasure();
    }
    else if(qualityName == "minSJ") {
      elementQualities[k] = e->distoShapeMeasure();
    }
    else if(qualityName == "gamma") {
      elementQualities[k] = e->gammaShapeMeasure();
    }
    else if(qualityName == "eta") {
      elementQualities[k] = e->etaShapeMeasure();
    }
    else if(qualityName == "minIsotropy") {
      elementQualities[k] = e->minIsotropyMeasure();
    }
    else if(qualityName == "angleShape") {
      elementQualities[k] = e->angleShapeMeasure();
    }
    else if(qualityName == "volume") {
      elementQualities[k] = e->getVolume();
    }
    else if(qualityName == "minEdge") {
      elementQualities[k] = e->minEdge();
    }
    else if(qualityName == "maxEdge") {
      elementQualities[k] = e->maxEdge();
    }
    else if(qualityName == "outerRadius") {
      elementQualities[k] = e->getOuterRadius();
    }
    else if(qualityName == "innerRadius") {
      elementQualities[k] = e->getInnerRadius();
    }
#if defined(HAVE_MESH)
    else if(qualityName == "minDetJac") {
      double min, max;
      jacobianBasedQuality::minMaxJacobianDeterminant(e, min, max);
      elementQualities[k] = min;
    }
    else if(qualityName == "maxDetJac") {
      double min, max;
      jacobianBasedQuality::minMaxJacobianDeterminant(e, min, max);
      elementQualities[k] = max;
    }
#endif
    else {
      if(k == begin) {
        Msg::Error("Unknown quality name '%s'", qualityName.c_str());
      }
      elementQualities[k] = 0.;
    }
  }
}

GMSH_API void gmsh::model::mesh::getJacobians(
  const int elementType, const std::vector<double> &localCoord,
  std::vector<double> &jacobians, std::vector<double> &determinants,
  std::vector<double> &coord, const int tag, const std::size_t task,
  const std::size_t numTasks)
{
  if(!_checkInit()) return;
  int numPoints = localCoord.size() / 3;
  if(!numPoints) {
    Msg::Warning("No evaluation points in getJacobians");
    return;
  }
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  int familyType = ElementType::getParentType(elementType);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  if(!numTasks) {
    Msg::Error("Number of tasks should be > 0");
    return;
  }

  // check arrays
  bool haveJacobians = !jacobians.empty();
  bool haveDeterminants = !determinants.empty();
  bool havePoints = !coord.empty();
  if((!haveDeterminants && !haveJacobians && !havePoints) ||
     (haveDeterminants && (numElements * numPoints != determinants.size())) ||
     (haveJacobians && (9 * numElements * numPoints != jacobians.size())) ||
     (havePoints && (3 * numElements * numPoints > coord.size()))) {
    if(numTasks > 1)
      Msg::Warning("Jacobians, determinants and points should be preallocated "
                   "if numTasks > 1");
    haveJacobians = haveDeterminants = havePoints = true;
    preallocateJacobians(elementType, numPoints, haveJacobians,
                         haveDeterminants, havePoints, jacobians, determinants,
                         coord, tag);
  }
  // get data
  if(familyType == TYPE_POLYG || familyType == TYPE_POLYH) {
    // the reference coordinates of polygons and polyhedra are the physical
    // ones
    const size_t begin = (task * numElements) / numTasks;
    const size_t end = ((task + 1) * numElements) / numTasks;
    for(size_t idx = begin * numPoints; idx < end * numPoints; idx++) {
      if(haveDeterminants) determinants[idx] = 1.;
      if(haveJacobians)
        for(int k = 0; k < 9; k++) jacobians[9 * idx + k] = (k % 4) ? 0. : 1.;
      if(havePoints)
        for(int k = 0; k < 3; k++)
          coord[3 * idx + k] = localCoord[3 * (idx % numPoints) + k];
    }
  }
  else {
    const size_t begin = (task * numElements) / numTasks;
    const size_t end = ((task + 1) * numElements) / numTasks;
    if(haveDeterminants && haveJacobians && havePoints) {
      std::vector<std::vector<SVector3>> gsf;
      size_t o = 0;
      size_t idx = begin * numPoints;
      for(std::size_t i = 0; i < entities.size(); i++) {
        for(std::size_t j = 0; j < elements[i].size(); j++) {
          if(o >= begin && o < end) {
            MElement *e = elements[i][j];
            if(gsf.size() == 0) {
              gsf.resize(numPoints);
              for(int k = 0; k < numPoints; k++) {
                double value[1256][3];
                e->getGradShapeFunctions(localCoord[3 * k],
                                         localCoord[3 * k + 1],
                                         localCoord[3 * k + 2], value);
                gsf[k].resize(e->getNumShapeFunctions());
                for(std::size_t l = 0; l < e->getNumShapeFunctions(); l++) {
                  gsf[k][l][0] = value[l][0];
                  gsf[k][l][1] = value[l][1];
                  gsf[k][l][2] = value[l][2];
                }
              }
            }
            for(int k = 0; k < numPoints; k++) {
              e->pnt(localCoord[3 * k], localCoord[3 * k + 1],
                     localCoord[3 * k + 2], &coord[idx * 3]);
              determinants[idx] = e->getJacobian(gsf[k], &jacobians[idx * 9]);
              idx++;
            }
          }
          o++;
        }
      }
    }
    else if(haveDeterminants && haveJacobians && !havePoints) {
      std::vector<std::vector<SVector3>> gsf;
      size_t o = 0;
      size_t idx = begin * numPoints;
      for(std::size_t i = 0; i < entities.size(); i++) {
        for(std::size_t j = 0; j < elements[i].size(); j++) {
          if(o >= begin && o < end) {
            MElement *e = elements[i][j];
            if(gsf.size() == 0) {
              gsf.resize(numPoints);
              for(int k = 0; k < numPoints; k++) {
                double value[1256][3];
                e->getGradShapeFunctions(localCoord[3 * k],
                                         localCoord[3 * k + 1],
                                         localCoord[3 * k + 2], value);
                gsf[k].resize(e->getNumShapeFunctions());
                for(std::size_t l = 0; l < e->getNumShapeFunctions(); l++) {
                  gsf[k][l][0] = value[l][0];
                  gsf[k][l][1] = value[l][1];
                  gsf[k][l][2] = value[l][2];
                }
              }
            }
            for(int k = 0; k < numPoints; k++) {
              determinants[idx] = e->getJacobian(gsf[k], &jacobians[idx * 9]);
              idx++;
            }
          }
          o++;
        }
      }
    }
    else if(haveDeterminants && !haveJacobians && havePoints) {
      std::vector<double> jac(9, 0.);
      std::vector<std::vector<SVector3>> gsf;
      size_t o = 0;
      size_t idx = begin * numPoints;
      for(std::size_t i = 0; i < entities.size(); i++) {
        for(std::size_t j = 0; j < elements[i].size(); j++) {
          if(o >= begin && o < end) {
            MElement *e = elements[i][j];
            if(gsf.size() == 0) {
              gsf.resize(numPoints);
              for(int k = 0; k < numPoints; k++) {
                double value[1256][3];
                e->getGradShapeFunctions(localCoord[3 * k],
                                         localCoord[3 * k + 1],
                                         localCoord[3 * k + 2], value);
                gsf[k].resize(e->getNumShapeFunctions());
                for(std::size_t l = 0; l < e->getNumShapeFunctions(); l++) {
                  gsf[k][l][0] = value[l][0];
                  gsf[k][l][1] = value[l][1];
                  gsf[k][l][2] = value[l][2];
                }
              }
            }
            for(int k = 0; k < numPoints; k++) {
              e->pnt(localCoord[3 * k], localCoord[3 * k + 1],
                     localCoord[3 * k + 2], &coord[idx * 3]);
              determinants[idx] = e->getJacobian(gsf[k], &jac[0]);
              idx++;
            }
          }
          o++;
        }
      }
    }
    else if(haveDeterminants && !haveJacobians && !havePoints) {
      std::vector<double> jac(9, 0.);
      std::vector<std::vector<SVector3>> gsf;
      size_t o = 0;
      size_t idx = begin * numPoints;
      for(std::size_t i = 0; i < entities.size(); i++) {
        for(std::size_t j = 0; j < elements[i].size(); j++) {
          if(o >= begin && o < end) {
            MElement *e = elements[i][j];
            if(gsf.size() == 0) {
              gsf.resize(numPoints);
              for(int k = 0; k < numPoints; k++) {
                double value[1256][3];
                e->getGradShapeFunctions(localCoord[3 * k],
                                         localCoord[3 * k + 1],
                                         localCoord[3 * k + 2], value);
                gsf[k].resize(e->getNumShapeFunctions());
                for(std::size_t l = 0; l < e->getNumShapeFunctions(); l++) {
                  gsf[k][l][0] = value[l][0];
                  gsf[k][l][1] = value[l][1];
                  gsf[k][l][2] = value[l][2];
                }
              }
            }
            for(int k = 0; k < numPoints; k++) {
              determinants[idx] = e->getJacobian(gsf[k], &jac[0]);
              idx++;
            }
          }
          o++;
        }
      }
    }
    else if(!haveDeterminants && haveJacobians && !havePoints) {
      std::vector<std::vector<SVector3>> gsf;
      size_t o = 0;
      size_t idx = begin * numPoints;
      for(std::size_t i = 0; i < entities.size(); i++) {
        for(std::size_t j = 0; j < elements[i].size(); j++) {
          if(o >= begin && o < end) {
            MElement *e = elements[i][j];
            if(gsf.size() == 0) {
              gsf.resize(numPoints);
              for(int k = 0; k < numPoints; k++) {
                double value[1256][3];
                e->getGradShapeFunctions(localCoord[3 * k],
                                         localCoord[3 * k + 1],
                                         localCoord[3 * k + 2], value);
                gsf[k].resize(e->getNumShapeFunctions());
                for(std::size_t l = 0; l < e->getNumShapeFunctions(); l++) {
                  gsf[k][l][0] = value[l][0];
                  gsf[k][l][1] = value[l][1];
                  gsf[k][l][2] = value[l][2];
                }
              }
            }
            for(int k = 0; k < numPoints; k++) {
              e->getJacobian(gsf[k], &jacobians[idx * 9]);
              idx++;
            }
          }
          o++;
        }
      }
    }
    else {
      Msg::Error("The case with 'haveDeterminants = %s', `haveJacobians = %s` "
                 "and 'havePoints = %s' is not yet implemented",
                 (haveDeterminants ? "true" : "false"),
                 (haveJacobians ? "true" : "false"),
                 (havePoints ? "true" : "false"));
      return;
    }
    // Add other combinaisons if necessary
  }
}

GMSH_API void gmsh::model::mesh::preallocateJacobians(
  const int elementType, const int numPoints, const bool allocateJacobians,
  const bool allocateDeterminants, const bool allocateCoord,
  std::vector<double> &jacobians, std::vector<double> &determinants,
  std::vector<double> &coord, const int tag)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  BasisFactory::getNodalBasis(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  if(!numElements) return;
  if(allocateJacobians) {
    jacobians.clear();
    jacobians.resize(9 * numElements * numPoints);
  }
  if(allocateDeterminants) {
    determinants.clear();
    determinants.resize(numElements * numPoints);
  }
  if(allocateCoord) {
    coord.clear();
    coord.resize(3 * numElements * numPoints);
  }
}

GMSH_API void gmsh::model::mesh::getJacobian(
  const std::size_t elementTag, const std::vector<double> &localCoord,
  std::vector<double> &jacobians, std::vector<double> &determinants,
  std::vector<double> &coord)
{
  if(!_checkInit()) return;
  MElement *e = GModel::current()->getMeshElementByTag(elementTag);
  if(!e) {
    Msg::Error("Unknown element %zu", elementTag);
    return;
  }
  int numPoints = localCoord.size() / 3;
  if(!numPoints) {
    Msg::Warning("No evaluation points in getJacobian");
    return;
  }
  std::vector<std::vector<SVector3>> gsf;
  gsf.resize(numPoints);
  jacobians.resize(9 * numPoints);
  determinants.resize(numPoints);
  coord.resize(3 * numPoints);
  if(e->getType() == TYPE_POLYG || e->getType() == TYPE_POLYH) {
    // the reference coordinates of polygons and polyhedra are the physical
    // ones
    for(int k = 0; k < numPoints; k++) {
      determinants[k] = 1.;
      for(int l = 0; l < 9; l++) jacobians[9 * k + l] = (l % 4) ? 0. : 1.;
      for(int l = 0; l < 3; l++) coord[3 * k + l] = localCoord[3 * k + l];
    }
    return;
  }
  for(int k = 0; k < numPoints; k++) {
    double value[1256][3];
    e->getGradShapeFunctions(localCoord[3 * k], localCoord[3 * k + 1],
                             localCoord[3 * k + 2], value);
    gsf[k].resize(e->getNumShapeFunctions());
    for(std::size_t l = 0; l < e->getNumShapeFunctions(); l++) {
      gsf[k][l][0] = value[l][0];
      gsf[k][l][1] = value[l][1];
      gsf[k][l][2] = value[l][2];
    }
  }
  for(int k = 0; k < numPoints; k++) {
    e->pnt(localCoord[3 * k], localCoord[3 * k + 1], localCoord[3 * k + 2],
           &coord[3 * k]);
    determinants[k] = e->getJacobian(gsf[k], &jacobians[9 * k]);
  }
}

// check that the wanted orientations exist and are not repeated
static bool _checkWantedOrientations(const std::vector<int> &wantedOrientations,
                                     int maxOrientation,
                                     const std::string &fsName, int familyType)
{
  if(wantedOrientations.size() > static_cast<std::size_t>(maxOrientation)) {
    Msg::Error("Asking for more orientations than there exist (max: %d)",
               maxOrientation);
    return false;
  }
  std::set<int> unique;
  for(int ori : wantedOrientations) {
    if(ori < 0 || ori >= maxOrientation) {
      Msg::Error(
        "Orientation %d does not exist for function space named '%s' on %s",
        ori, fsName.c_str(),
        ElementType::nameOfParentType(familyType, true).c_str());
      return false;
    }
    if(!unique.insert(ori).second) {
      Msg::Error("Duplicate wanted orientation %d", ori);
      return false;
    }
  }
  return true;
}

// the name, the order and the number of components of a function space type,
// and the lowest order of its functions if the order is a range "M:N" (for
// the hierarchical bases, the functions of orders M to N)
static bool _getFunctionSpaceInfo(const std::string &fsType,
                                  std::string &fsName, int &fsOrder,
                                  int &fsComp, int *fsMinOrder = nullptr)
{
  if(fsMinOrder) *fsMinOrder = 0;
  if(fsType.empty() || fsType == "None") {
    fsName = "";
    fsOrder = 0;
    fsComp = 0;
    return true;
  }
  if(fsType == "IsoParametric" || fsType == "Lagrange") {
    fsName = "Lagrange";
    fsOrder = -1;
    fsComp = 1;
    return true;
  }
  if(fsType == "GradIsoParametric" || fsType == "GradLagrange") {
    fsName = "GradLagrange";
    fsOrder = -1;
    fsComp = 3;
    return true;
  }
  // a name followed by the order, e.g. "HcurlLegendreNoGrad2", or by a range
  // of orders, e.g. "HcurlLegendreGrad2:2"
  std::size_t n = fsType.find_last_not_of("0123456789");
  if(n == std::string::npos || n + 1 == fsType.size()) return false;
  if(fsType[n] == '-') n--; // negative orders, which are rejected later
  // orders of at most 4 digits, larger ones being rejected
  if(fsType.size() - n - 1 > 5) return false;
  fsOrder = atoi(fsType.substr(n + 1).c_str());
  int minOrder = 0;
  if(fsType[n] == ':') {
    std::size_t m = fsType.find_last_not_of("0123456789", n - 1);
    if(m == std::string::npos || m + 1 == n || n - m - 1 > 4) return false;
    minOrder = atoi(fsType.substr(m + 1, n - m - 1).c_str());
    n = m;
    if(fsType.substr(0, 8) == "Lagrange" ||
       fsType.substr(0, 12) == "GradLagrange")
      return false;
  }
  fsName = fsType.substr(0, n + 1);
  if(fsMinOrder) *fsMinOrder = minOrder;
  if(fsName == "Lagrange" || fsName == "H1Legendre" || fsName == "L2Legendre" ||
     fsName.substr(0, 15) == "DivHdivLegendre") {
    fsComp = 1;
    return true;
  }
  if(fsName == "GradLagrange" || fsName == "GradH1Legendre" ||
     fsName.substr(0, 13) == "HcurlLegendre" ||
     fsName.substr(0, 17) == "CurlHcurlLegendre" ||
     fsName.substr(0, 12) == "HdivLegendre") {
    fsComp = 3;
    return true;
  }
  return false;
}

// The THex (hexahedra with split faces, see MTHexahedron.h) are first order
// elements with a basis of their own: only that (isoparametric) basis is
// available on them, as the Lagrange basis of order 1, and no higher order or
// hierarchical basis (an error is printed); fsOrder 1 is made -1 (isoparametric)
static bool _checkTHexFunctionSpace(int elementType, const std::string &fsName,
                                    int &fsOrder)
{
  if(!THex::isTHex(elementType) || fsName.empty()) return true;
  if((fsName == "Lagrange" || fsName == "GradLagrange") &&
     (fsOrder == -1 || fsOrder == 1)) {
    fsOrder = -1;
    return true;
  }
  Msg::Error("Function space '%s%s' not available on the THex (element type "
             "%d): the THex are first order elements, with their "
             "isoparametric basis only (\"Lagrange\", \"GradLagrange\"); "
             "higher orders and hierarchical bases are not supported",
             fsName.c_str(), fsOrder > 0 ? std::to_string(fsOrder).c_str() : "",
             elementType);
  return false;
}

GMSH_API void gmsh::model::mesh::getBasisFunctions(
  const int elementType, const std::vector<double> &localCoord,
  const std::string &functionSpaceType, int &numComponents,
  std::vector<double> &basisFunctions, int &numOrientations,
  const std::vector<int> &wantedOrientations)
{
  if(!_checkInit()) return;
  numComponents = 0;
  basisFunctions.clear();
  std::string fsName = "";
  int fsOrder = 0;
  int minOrder = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, fsOrder, numComponents,
                            &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return;
  }
  if(!_checkTHexFunctionSpace(elementType, fsName, fsOrder)) {
    numComponents = 0;
    return;
  }

  const std::size_t numberOfGaussPoints = localCoord.size() / 3;
  const int familyType = ElementType::getParentType(elementType);
  if(familyType == TYPE_POLYG || familyType == TYPE_POLYH) {
    Msg::Error("No basis functions for polygons and polyhedra (see "
               "getPolytopeSimplices)");
    return;
  }

  if(fsName == "Lagrange" || fsName == "GradLagrange") { // Lagrange type
    if(!_checkWantedOrientations(wantedOrientations, 1, fsName, familyType))
      return;
    const nodalBasis *basis = nullptr;
    if(numComponents) {
      if(fsOrder == -1) { // isoparametric
        basis = BasisFactory::getNodalBasis(elementType);
      }
      else {
        int newType = ElementType::getType(familyType, fsOrder, false);
        basis = BasisFactory::getNodalBasis(newType);
      }
    }
    if(basis) {
      const std::size_t n = basis->getNumShapeFunctions();
      basisFunctions.resize(n * numComponents * numberOfGaussPoints, 0.);
      double s[1256], ds[1256][3];
      for(std::size_t i = 0; i < numberOfGaussPoints; i++) {
        double u = localCoord[i * 3];
        double v = localCoord[i * 3 + 1];
        double w = localCoord[i * 3 + 2];
        switch(numComponents) {
        case 1:
          basis->f(u, v, w, s);
          for(std::size_t j = 0; j < n; j++) basisFunctions[n * i + j] = s[j];
          break;
        case 3:
          basis->df(u, v, w, ds);
          for(std::size_t j = 0; j < n; j++) {
            basisFunctions[n * 3 * i + 3 * j] = ds[j][0];
            basisFunctions[n * 3 * i + 3 * j + 1] = ds[j][1];
            basisFunctions[n * 3 * i + 3 * j + 2] = ds[j][2];
          }
          break;
        }
      }
    }
    numOrientations = 1;
  }
  else { // Hierarchical type
#if defined(HAVE_HIERARCHICAL_BASIS)
    // Note on the correspondance between the function space types defined here
    // and those in GetDP:
    //
    // In GetDP, a function space is a sum of families of basis functions, each
    // family adding the functions of a given (half-integer) order on a type of
    // entity; here a function space type selects the functions of a range of
    // orders, and getKeysInformation() gives the entity type of each function
    // (0: node, 1: edge, 2: face, 3: element). The families of GetDP and these
    // selections span the same spaces, on simplices, but are not made of the
    // same functions:
    //
    //  GetDP           order  function space type     entity   remark
    //  --------------------------------------------------------------------------
    //  BF_Node         1      H1Legendre1             node
    //  BF_Node_2E      2      H1Legendre2:2           edge
    //  BF_Node_2F      2      H1Legendre2:2           face     quadrangles
    //  BF_Node_2V      2      H1Legendre2:2           element  hexahedra
    //  BF_Node_3E      3      H1Legendre3:3           edge
    //  BF_Node_3F      3      H1Legendre3:3           face
    //  BF_Node_3V      3      H1Legendre3:3           element
    //  BF_GradNode...         GradH1Legendre...                as BF_Node...
    //  BF_Edge         0.5    HcurlLegendre0          edge     Whitney
    //  BF_Edge_2E      1      HcurlLegendreGrad1:1    edge     grad BF_Node_2E
    //  BF_Edge_3F_a,b  1.5    HcurlLegendreNoGrad2:2  face     2 per triangle
    //  BF_Edge_4E      2      HcurlLegendreGrad2:2    edge     grad BF_Node_3E
    //  BF_Edge_4F      2      HcurlLegendreGrad2:2    face     grad BF_Node_3F
    //  BF_CurlEdge...         CurlHcurlLegendre...             as BF_Edge...
    //  BF_Facet        0.5    HdivLegendre0           face     edge in 2D
    //  BF_DivFacet     0      DivHdivLegendre0        face     edge in 2D
    //  BF_Volume       0      L2Legendre0             element
    //
    // The functions of GetDP's H(curl) orders are then:
    //
    //  GetDP order  function space types
    //  -------------------------------------------------------------------------
    //  0.5          HcurlLegendre0
    //  1            HcurlLegendre1 (= HcurlLegendre0 + HcurlLegendre1:1)
    //  1.5          HcurlLegendreNoGrad2 + HcurlLegendreGrad1 (= HcurlLegendre1
    //               + HcurlLegendreNoGrad2:2): Nedelec of the first kind
    //  2            HcurlLegendre2 (= HcurlLegendreNoGrad2 + HcurlLegendreGrad2)
    //  p + 0.5      HcurlLegendreNoGrad<p+1> + HcurlLegendreGrad<p>
    //  p + 1        HcurlLegendre<p+1>
    //
    // BF_Edge_3F_c (with BF_Edge_3F_a and BF_Edge_3F_b) spans the face
    // functions of HcurlLegendre2:2, i.e. adds the gradients of BF_Node_3F. On
    // quadrangles and hexahedra, the functions of order 1 (HcurlLegendre1:1)
    // also contain rotational face and element functions, and GetDP's
    // BF_Edge_2E are not gradients: there, GetDP's orders do not match the
    // parts of these spaces.  Gauging the H(curl) spaces, as with the
    // tree-cotree gauge on BF_Edge in GetDP, amounts to leaving out the
    // gradients (HcurlLegendreGrad) and gauging the lowest order functions
    // (HcurlLegendre0).
    HierarchicalBasis *basis =
      HierarchicalBasis::create(fsName, familyType, fsOrder, minOrder);
    if(!basis) return;
    if(_checkWantedOrientations(wantedOrientations,
                                basis->getNumberOfOrientations(), fsName,
                                familyType)) {
      numOrientations = basis->getNumberOfOrientations();
      basis->evaluate(localCoord, wantedOrientations, basisFunctions);
    }
    delete basis;
#else
    Msg::Error("Function space '%s' requires the hierarchical basis module",
               fsName.c_str());
#endif
  }
}

// the longest chain of periodic entities followed: a longer one would be a
// cycle, which the meshing does not allow
static const int MAX_PERIODIC_CHAIN = 1000;

// the master node of the node v of the periodic entity ge, or nullptr
static MVertex *_getMasterNode(GEntity *ge, MVertex *v)
{
  auto it = ge->correspondingVertices.find(v);
  if(it != ge->correspondingVertices.end()) return it->second;
  it = ge->correspondingHighOrderVertices.find(v);
  if(it != ge->correspondingHighOrderVertices.end()) return it->second;
  return nullptr;
}

// the master node of a node on a periodic entity, following the chains of
// periodic entities (the node itself if it is not on a periodic entity)
static MVertex *_masterNode(MVertex *v)
{
  for(int i = 0; i < MAX_PERIODIC_CHAIN; i++) {
    GEntity *ge = v->onWhat();
    MVertex *m =
      (ge && ge->getMeshMaster() != ge) ? _getMasterNode(ge, v) : nullptr;
    if(!m || m == v) return v;
    v = m;
  }
  Msg::Warning("Chain of periodic entities longer than %d from node %zu",
               MAX_PERIODIC_CHAIN, v->getNum());
  return v;
}

// the orientation of an element for the hierarchical basis functions: the
// rank of the order of the tags of its vertices among the permutations of the
// vertices in lexicographic order (its Lehmer code, in Horner form); if
// periodic is set, the vertices are ordered by the tags of their master nodes,
// then by their own tags, so that the entities of a periodic curve or surface
// are oriented as those of the master curve or surface
static int _orientation(MElement *e, int numVertices, bool periodic)
{
  std::pair<std::size_t, std::size_t> key[8];
  for(int i = 0; i < numVertices; i++) {
    MVertex *v = e->getVertex(i);
    key[i] = {periodic ? _masterNode(v)->getNum() : v->getNum(), v->getNum()};
  }
  int orientation = 0;
  for(int i = 0; i < numVertices; i++) {
    // the number of vertices after the i-th one with a smaller key
    int smaller = 0;
    for(int j = i + 1; j < numVertices; j++)
      if(key[j] < key[i]) smaller++;
    orientation = orientation * (numVertices - i) + smaller;
  }
  return orientation;
}

// (the names given by _getFunctionSpaceInfo)
static bool _isLagrange(const std::string &fsName)
{ return fsName == "Lagrange" || fsName == "GradLagrange"; }

// whether a hierarchical function space is available on the elements of a
// family (an error is printed otherwise)
static bool _isHierarchicalAvailable(const std::string &fsName, int familyType,
                                     int order, int minOrder)
{
#if defined(HAVE_HIERARCHICAL_BASIS)
  HierarchicalBasis *basis =
    HierarchicalBasis::create(fsName, familyType, order, minOrder);
  delete basis;
  return basis != nullptr;
#else
  Msg::Error("Function space '%s' requires the hierarchical basis module",
             fsName.c_str());
  return false;
#endif
}

GMSH_API void gmsh::model::mesh::getBasisFunctionsOrientation(
  const int elementType, const std::string &functionSpaceType,
  std::vector<int> &basisFunctionsOrientation, const int tag,
  const std::size_t task, const std::size_t numTasks, const bool periodic)
{
  if(!_checkInit()) return;

  int basisOrder = 0, minOrder = 0;
  std::string fsName = "";
  int numComponents = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, basisOrder,
                            numComponents, &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return;
  }
  if(!_checkTHexFunctionSpace(elementType, fsName, basisOrder)) return;

  const int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  const int familyType = ElementType::getParentType(elementType);
  if(!fsName.empty() && !_isLagrange(fsName) &&
     !_isHierarchicalAvailable(fsName, familyType, basisOrder, minOrder))
    return;
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();

  if(basisFunctionsOrientation.empty() ||
     numElements != basisFunctionsOrientation.size()) {
    if(numTasks > 1) {
      Msg::Warning(
        "basisFunctionsOrientation should be preallocated if numTasks > 1");
    }
    preallocateBasisFunctionsOrientation(elementType, basisFunctionsOrientation,
                                         tag);
  }

  if(fsName == "Lagrange" || fsName == "GradLagrange") { // Lagrange type
    const std::size_t begin = task * numElements / numTasks;
    const std::size_t end = (task + 1) * numElements / numTasks;
    for(std::size_t iElement = begin; iElement < end; ++iElement) {
      basisFunctionsOrientation[iElement] = 0;
    }
  }
  else { // Hierarchical type
    const int numVertices =
      ElementType::getNumVertices(ElementType::getType(familyType, 1, false));
    std::size_t entityOffset = 0;
    for(std::size_t iEntity = 0; iEntity < entities.size(); ++iEntity) {
      std::size_t localNumElements = elements[iEntity].size();
      const std::size_t begin = task * localNumElements / numTasks;
      const std::size_t end = (task + 1) * localNumElements / numTasks;
      for(std::size_t iElement = begin; iElement < end; ++iElement)
        basisFunctionsOrientation[entityOffset + iElement] =
          _orientation(elements[iEntity][iElement], numVertices, periodic);
      entityOffset += localNumElements;
    }
  }
  return;
}

GMSH_API void gmsh::model::mesh::getBasisFunctionsOrientationForElement(
  const std::size_t elementTag, const std::string &functionSpaceType,
  int &basisFunctionsOrientation, const bool periodic)
{
  if(!_checkInit()) return;

  int basisOrder = 0;
  std::string fsName = "";
  int numComponents = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, basisOrder,
                            numComponents)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return;
  }

  MElement *e = GModel::current()->getMeshElementByTag(elementTag);
  if(!e) {
    Msg::Error("Unknown element %zu", elementTag);
    return;
  }
  int elementType = e->getTypeForMSH();
  if(!_checkTHexFunctionSpace(elementType, fsName, basisOrder)) return;
  int familyType = ElementType::getParentType(elementType);

  if(fsName == "Lagrange" || fsName == "GradLagrange") { // Lagrange type
    basisFunctionsOrientation = 0;
  }
  else { // Hierarchical type
    const int numVertices =
      ElementType::getNumVertices(ElementType::getType(familyType, 1, false));
    basisFunctionsOrientation = _orientation(e, numVertices, periodic);
  }
  return;
}

GMSH_API int
gmsh::model::mesh::getNumberOfOrientations(const int elementType,
                                           const std::string &functionSpaceType)
{
  if(!_checkInit()) return -1;

  int basisOrder = 0, minOrder = 0;
  std::string fsName = "";
  int numComponents = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, basisOrder,
                            numComponents, &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return 0;
  }
  if(!_checkTHexFunctionSpace(elementType, fsName, basisOrder)) return 0;

  if(fsName == "Lagrange" || fsName == "GradLagrange") { // Lagrange type
    return 1;
  }
  else { // Hierarchical type
    const int familyType = ElementType::getParentType(elementType);
    if(!fsName.empty() &&
       !_isHierarchicalAvailable(fsName, familyType, basisOrder, minOrder))
      return 0;
    const unsigned int numVertices =
      ElementType::getNumVertices(ElementType::getType(familyType, 1, false));
    // one orientation per permutation of the vertices
    int factorial = 1;
    for(unsigned int i = 2; i <= numVertices; i++) factorial *= i;
    return factorial;
  }

  return 0;
}

GMSH_API void gmsh::model::mesh::preallocateBasisFunctionsOrientation(
  const int elementType, std::vector<int> &basisFunctionsOrientation,
  const int tag)
{
  if(!_checkInit()) return;

  const int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);

  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  if(!numElements) return;
  basisFunctionsOrientation.resize(numElements);
}

GMSH_API void
gmsh::model::mesh::getEdges(const std::vector<std::size_t> &nodeTags,
                            std::vector<std::size_t> &edgeTags,
                            std::vector<int> &edgeOrientations)
{
  edgeTags.clear();
  edgeOrientations.clear();
  std::size_t numEdges = nodeTags.size() / 2;
  if(!numEdges) return;
  edgeTags.resize(numEdges);
  edgeOrientations.resize(numEdges);
  for(std::size_t i = 0; i < numEdges; i++) {
    std::size_t n0 = nodeTags[2 * i];
    std::size_t n1 = nodeTags[2 * i + 1];
    MVertex *v0 = GModel::current()->getMeshVertexByTag(n0);
    MVertex *v1 = GModel::current()->getMeshVertexByTag(n1);
    if(v0 && v1) {
      MEdge edge;
      edgeTags[i] = GModel::current()->getMEdge(v0, v1, edge);
      if(edge.getMinVertex() == v0 && edge.getMaxVertex() == v1)
        edgeOrientations[i] = 1;
      else if(edge.getMaxVertex() == v0 && edge.getMinVertex() == v1)
        edgeOrientations[i] = -1;
      else
        edgeOrientations[i] = 0;
    }
    else {
      Msg::Error("Unknown node %d or %d", n0, n1);
    }
  }
}

GMSH_API void gmsh::model::mesh::getFaces(
  const std::vector<std::size_t> &nodeTags, const std::vector<int> &faceSizes,
  std::vector<std::size_t> &faceTags, std::vector<int> &orientations)
{
  faceTags.clear();
  orientations.clear();
  std::size_t numFaces = faceSizes.size(), numNodes = 0;
  for(auto n : faceSizes) {
    if(n < 3) {
      Msg::Error("A face needs at least 3 nodes");
      return;
    }
    numNodes += n;
  }
  if(numNodes != nodeTags.size()) {
    Msg::Error("Face sizes do not match the number of face nodes");
    return;
  }
  if(!numFaces) return;
  faceTags.resize(numFaces);
  orientations.resize(numFaces, 0); // TODO
  GModel *m = GModel::current();
  std::vector<MVertex *> v;
  std::size_t idx = 0;
  for(std::size_t i = 0; i < numFaces; i++) {
    v.resize(faceSizes[i]);
    for(int j = 0; j < faceSizes[i]; j++) {
      v[j] = m->getMeshVertexByTag(nodeTags[idx + j]);
      if(!v[j]) {
        Msg::Error("Unknown node %zu", nodeTags[idx + j]);
        return;
      }
    }
    idx += faceSizes[i];
    MFace f(v);
    auto it = m->getMFaces().find(f);
    faceTags[i] = (it == m->getMFaces().end()) ? 0 : it->second;
  }
}

GMSH_API void gmsh::model::mesh::createEdges(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  GModel::current()->createMEdges(dimTags);
}

GMSH_API void gmsh::model::mesh::createFaces(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  GModel::current()->createMFaces(dimTags);
}

GMSH_API void
gmsh::model::mesh::getAllEdges(std::vector<std::size_t> &edgeTags,
                               std::vector<std::size_t> &edgeNodes)
{
  if(!_checkInit()) return;
  GModel *m = GModel::current();
  edgeTags.clear();
  edgeTags.reserve(m->getNumMEdges());
  edgeNodes.clear();
  edgeNodes.reserve(m->getNumMEdges() * 2);
  for(auto it = m->firstMEdge(); it != m->lastMEdge(); ++it) {
    edgeTags.push_back(it->second);
    edgeNodes.push_back(it->first.getVertex(0)->getNum());
    edgeNodes.push_back(it->first.getVertex(1)->getNum());
  }
}

GMSH_API void gmsh::model::mesh::getFacesByType(
  const int faceType, const std::vector<std::size_t> &nodeTags,
  std::vector<std::size_t> &faceTags, std::vector<int> &orientations)
{
  faceTags.clear();
  orientations.clear();
  if(faceType < 3 || nodeTags.size() % faceType) {
    Msg::Error("Number of node tags should be a multiple of the face type");
    return;
  }
  std::vector<int> faceSizes(nodeTags.size() / faceType, faceType);
  getFaces(nodeTags, faceSizes, faceTags, orientations);
}

GMSH_API void
gmsh::model::mesh::getAllFaces(std::vector<std::size_t> &faceTags,
                               std::vector<std::size_t> &faceNodes,
                               std::vector<int> &faceSizes)
{
  if(!_checkInit()) return;
  faceTags.clear();
  faceNodes.clear();
  faceSizes.clear();
  GModel *m = GModel::current();
  for(auto it = m->firstMFace(); it != m->lastMFace(); ++it) {
    faceTags.push_back(it->second);
    faceSizes.push_back((int)it->first.getNumVertices());
    for(std::size_t j = 0; j < it->first.getNumVertices(); j++)
      faceNodes.push_back(it->first.getVertex(j)->getNum());
  }
}

GMSH_API void
gmsh::model::mesh::addEdges(const std::vector<std::size_t> &edgeTags,
                            const std::vector<std::size_t> &edgeNodes)
{
  if(!_checkInit()) return;
  if(edgeTags.size() * 2 != edgeNodes.size()) {
    Msg::Error("Wrong number of edge nodes");
    return;
  }
  GModel *m = GModel::current();
  for(std::size_t i = 0; i < edgeTags.size(); i++) {
    MVertex *v[2];
    for(int j = 0; j < 2; j++) {
      v[j] = m->getMeshVertexByTag(edgeNodes[2 * i + j]);
      if(!v[j]) {
        Msg::Error("Unknown node %zu", edgeNodes[2 * i + j]);
        return;
      }
    }
    MEdge e(v[0], v[1]);
    m->addMEdge(std::move(e), edgeTags[i]);
  }
}

GMSH_API void
gmsh::model::mesh::addFaces(const std::vector<std::size_t> &faceTags,
                            const std::vector<std::size_t> &faceNodes,
                            const std::vector<int> &faceSizes)
{
  if(!_checkInit()) return;
  std::size_t numNodes = 0;
  for(auto n : faceSizes) {
    if(n < 3) {
      Msg::Error("A face needs at least 3 nodes");
      return;
    }
    numNodes += n;
  }
  if(faceTags.size() != faceSizes.size() || numNodes != faceNodes.size()) {
    Msg::Error("Wrong number of face sizes or face nodes");
    return;
  }
  GModel *m = GModel::current();
  std::vector<MVertex *> v;
  std::size_t idx = 0;
  for(std::size_t i = 0; i < faceTags.size(); i++) {
    v.resize(faceSizes[i]);
    for(int j = 0; j < faceSizes[i]; j++) {
      v[j] = m->getMeshVertexByTag(faceNodes[idx + j]);
      if(!v[j]) {
        Msg::Error("Unknown node %zu", faceNodes[idx + j]);
        return;
      }
    }
    idx += faceSizes[i];
    MFace f(v);
    m->addMFace(std::move(f), faceTags[i]);
  }
}

// the barycenter of the nodes
static void _barycenter(MVertex *const *nodes, std::size_t n, double *xyz)
{
  xyz[0] = xyz[1] = xyz[2] = 0.;
  for(std::size_t i = 0; i < n; i++) {
    xyz[0] += nodes[i]->x();
    xyz[1] += nodes[i]->y();
    xyz[2] += nodes[i]->z();
  }
  for(int i = 0; i < 3; i++) xyz[i] /= n;
}

// append a key, and the coordinates locating it if returnCoord is set
static void _addKey(int typeKey, std::size_t entityKey, const double *xyz,
                    std::vector<int> &typeKeys,
                    std::vector<std::size_t> &entityKeys,
                    std::vector<double> &coord, bool returnCoord)
{
  typeKeys.push_back(typeKey);
  entityKeys.push_back(entityKey);
  if(returnCoord) {
    coord.push_back(xyz[0]);
    coord.push_back(xyz[1]);
    coord.push_back(xyz[2]);
  }
}

// the keys of the Lagrange basis functions of element e: one per node
static void _addLagrangeKeys(MElement *e, std::vector<int> &typeKeys,
                             std::vector<std::size_t> &entityKeys,
                             std::vector<double> &coord, bool returnCoord)
{
  for(std::size_t k = 0; k < e->getNumVertices(); ++k) {
    MVertex *v = e->getVertex(k);
    double xyz[3] = {v->x(), v->y(), v->z()};
    _addKey(0, v->getNum(), xyz, typeKeys, entityKeys, coord, returnCoord);
  }
}

#if defined(HAVE_HIERARCHICAL_BASIS)
// the type key of a hierarchical basis function: 4 times its position on its
// vertex, edge, face or element, plus the type of the entity (0 to 3), which
// makes the keys unique and independent of the order of the basis
static int _typeKey(const HierarchicalBasis::Function &f)
{ return 4 * f.position + f.type; }

// The master of the elements of a periodic entity, to key their functions as
// those of the master entity: the master node of each node of an element, the
// master entity, and, on surfaces, the curve of each mesh line of the model and,
// if some curves have no mesh lines, the edges on the boundary of the mesh of
// the (slave) entity
struct periodicMaster {
  std::map<MVertex *, MVertex *> nodes;
  GEntity *entity;
  std::unordered_map<MEdge, GEdge *, MEdgeHash, MEdgeEqual> curves;
  std::unordered_set<MEdge, MEdgeHash, MEdgeEqual> boundary;
};

// The curve on which lies the mesh edge (a, b) of the master entity, or
// nullptr: the curve of which it is a mesh line or, if the curves have no mesh
// lines (e.g. in a mesh read from a file in which only the elements of the
// physical groups were saved) and the edge is on the boundary of the mesh of
// the entity, the curve given by the entities of its nodes: the curve on which
// one of them lies, or else the curve of the master entity without inner nodes
// joining their points
static GEdge *_curveOfEdge(MVertex *a, MVertex *b, const periodicMaster &master,
                           bool boundary)
{
  GEntity *ea = a->onWhat(), *eb = b->onWhat();
  if(!ea || !eb || ea->dim() > 1 || eb->dim() > 1) return nullptr;
  auto it = master.curves.find(MEdge(a, b));
  if(it != master.curves.end()) return it->second;
  if(!boundary) return nullptr;
  if(ea->dim() == 0) std::swap(ea, eb);
  if(ea->dim() == 1) // a boundary edge with a node inside a curve is on it
    return (eb == ea || eb->dim() == 0) ? static_cast<GEdge *>(ea) : nullptr;
  for(auto c : master.entity->edges()) {
    GVertex *v0 = c->getBeginVertex(), *v1 = c->getEndVertex();
    if(c->mesh_vertices.empty() &&
       ((v0 == ea && v1 == eb) || (v0 == eb && v1 == ea)))
      return c;
  }
  return nullptr;
}

// Follow the chains of periodic entities from the mesh edge or face given by
// its nodes, of an element of the master entity: while the entity it lies on
// (the curve on which it lies for an edge, see _curveOfEdge, the master entity
// otherwise) is periodic, its nodes are replaced by their master nodes on that
// entity, so that it ends on an entity which is not periodic. E.g. for a cell
// periodic in x and y, an edge along the corner x = 1, y = 1 has its master on
// the curve x = 0, y = 1, which is itself periodic in y: the edge reached is on
// the curve x = 0, y = 0. Stops at the last entity whose master nodes are all
// known. boundary: whether the edge is on the boundary of the mesh of the
// entity
static void _followPeriodicChains(std::vector<MVertex *> &nodes,
                                  const periodicMaster &master,
                                  bool boundary = false)
{
  GEntity *e = master.entity;
  if(nodes.size() == 2) {
    GEdge *c = _curveOfEdge(nodes[0], nodes[1], master, boundary);
    if(c) e = c;
  }
  std::vector<MVertex *> m(nodes.size());
  for(int i = 0; e->getMeshMaster() != e; i++) {
    if(i == MAX_PERIODIC_CHAIN) {
      Msg::Warning("Chain of periodic entities longer than %d from %s",
                   MAX_PERIODIC_CHAIN,
                   _getEntityName(e->dim(), e->tag()).c_str());
      return;
    }
    for(std::size_t k = 0; k < nodes.size(); k++) {
      m[k] = _getMasterNode(e, nodes[k]);
      if(!m[k]) return;
    }
    nodes = m;
    e = e->getMeshMaster();
  }
}

// the keys of the given functions of a hierarchical basis of element e: the
// vertex functions keyed by their node, the functions of each edge and face by
// the global number of the edge or the face, the bubble functions by the
// element; if master is given, the keys of the corresponding functions of the
// master entity at the end of the chains of periodic entities, the nodes, the
// edges and the faces being replaced by those of the master nodes (see
// _masterNode and _followPeriodicChains)
static void _addHierarchicalKeys(
  MElement *e, const std::vector<HierarchicalBasis::Function> &functions,
  std::vector<int> &typeKeys, std::vector<std::size_t> &entityKeys,
  std::vector<double> &coord, bool returnCoord,
  const periodicMaster *master = nullptr)
{
  auto node = [&](MVertex *v) {
    if(!master) return v;
    auto it = master->nodes.find(v);
    return (it == master->nodes.end()) ? v : it->second;
  };
  // the global number and the barycenter of each edge and face of the element
  // with functions, computed once
  std::size_t edges[12], faces[6];
  double edgeXyz[12][3], faceXyz[6][3], elementXyz[3];
  bool edgeDone[12] = {false}, faceDone[6] = {false}, elementDone = false;
  for(auto &f : functions) {
    std::size_t key = 0;
    double *xyz = nullptr, nodeXyz[3];
    if(f.type == 0) {
      MVertex *v = node(e->getVertex(f.entity));
      if(master) v = _masterNode(v);
      key = v->getNum();
      nodeXyz[0] = v->x();
      nodeXyz[1] = v->y();
      nodeXyz[2] = v->z();
      xyz = nodeXyz;
    }
    else if(f.type == 1) {
      if(!edgeDone[f.entity]) {
        MEdge edge = e->getEdge(f.entity);
        if(master) {
          bool boundary = master->boundary.count(edge) > 0;
          std::vector<MVertex *> n = {node(edge.getVertex(0)),
                                      node(edge.getVertex(1))};
          _followPeriodicChains(n, *master, boundary);
          edge = MEdge(n[0], n[1]);
        }
        if(returnCoord) {
          MVertex *v[2] = {edge.getVertex(0), edge.getVertex(1)};
          _barycenter(v, 2, edgeXyz[f.entity]);
        }
        edges[f.entity] = GModel::current()->addMEdge(std::move(edge));
        edgeDone[f.entity] = true;
      }
      key = edges[f.entity];
      xyz = edgeXyz[f.entity];
    }
    else if(f.type == 2) {
      if(!faceDone[f.entity]) {
        MFace face = e->getFaceSolin(f.entity);
        if(master) {
          std::vector<MVertex *> v(face.getNumVertices());
          for(std::size_t k = 0; k < v.size(); k++)
            v[k] = node(face.getVertex(k));
          _followPeriodicChains(v, *master);
          face = MFace(v);
        }
        if(returnCoord) {
          MVertex *v[4];
          for(std::size_t k = 0; k < face.getNumVertices(); k++)
            v[k] = face.getVertex(k);
          _barycenter(v, face.getNumVertices(), faceXyz[f.entity]);
        }
        faces[f.entity] = GModel::current()->addMFace(std::move(face));
        faceDone[f.entity] = true;
      }
      key = faces[f.entity];
      xyz = faceXyz[f.entity];
    }
    else {
      if(!elementDone && returnCoord) {
        std::vector<MVertex *> v;
        e->getVertices(v);
        _barycenter(v.data(), v.size(), elementXyz);
      }
      elementDone = true;
      key = e->getNum();
      xyz = elementXyz;
    }
    _addKey(_typeKey(f), key, xyz, typeKeys, entityKeys, coord, returnCoord);
  }
}
#endif

GMSH_API void gmsh::model::mesh::getKeys(const int elementType,
                                         const std::string &functionSpaceType,
                                         std::vector<int> &typeKeys,
                                         std::vector<std::size_t> &entityKeys,
                                         std::vector<double> &coord,
                                         const int tag, const bool returnCoord)
{
  if(!_checkInit()) return;
  coord.clear();
  typeKeys.clear();
  entityKeys.clear();
  int order = 0;
  int numComponents = 0;
  std::string fsName = "";
  int minOrder = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, order, numComponents,
                            &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return;
  }
  if(!_checkTHexFunctionSpace(elementType, fsName, order)) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  int familyType = ElementType::getParentType(elementType);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(const _ElementsByType &el : elements) numElements += el.size();

  if(_isLagrange(fsName)) {
    std::size_t n = numElements * ElementType::getNumVertices(elementType);
    typeKeys.reserve(n);
    entityKeys.reserve(n);
    if(returnCoord) coord.reserve(3 * n);
    for(const _ElementsByType &el : elements)
      for(std::size_t j = 0; j < el.size(); j++)
        _addLagrangeKeys(el[j], typeKeys, entityKeys, coord, returnCoord);
    return;
  }

#if defined(HAVE_HIERARCHICAL_BASIS)
  HierarchicalBasis *basis =
    HierarchicalBasis::create(fsName, familyType, order, minOrder);
  if(!basis) return;
  std::size_t n = numElements * basis->getNumFunctions();
  typeKeys.reserve(n);
  entityKeys.reserve(n);
  if(returnCoord) coord.reserve(3 * n);
  for(const _ElementsByType &el : elements)
    for(std::size_t j = 0; j < el.size(); j++)
      _addHierarchicalKeys(el[j], basis->getFunctions(), typeKeys, entityKeys,
                           coord, returnCoord);
  delete basis;
#else
  Msg::Error("Function space '%s' requires the hierarchical basis module",
             fsName.c_str());
#endif
}

GMSH_API void gmsh::model::mesh::getKeysForElement(
  const std::size_t elementTag, const std::string &functionSpaceType,
  std::vector<int> &typeKeys, std::vector<std::size_t> &entityKeys,
  std::vector<double> &coord, const bool returnCoord)
{
  if(!_checkInit()) return;
  coord.clear();
  typeKeys.clear();
  entityKeys.clear();
  int order = 0;
  int numComponents = 0;
  std::string fsName = "";
  int minOrder = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, order, numComponents,
                            &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return;
  }
  MElement *e = GModel::current()->getMeshElementByTag(elementTag);
  if(!e) {
    Msg::Error("Unknown element %zu", elementTag);
    return;
  }
  if(!_checkTHexFunctionSpace(e->getTypeForMSH(), fsName, order)) return;
  if(_isLagrange(fsName)) {
    _addLagrangeKeys(e, typeKeys, entityKeys, coord, returnCoord);
    return;
  }
#if defined(HAVE_HIERARCHICAL_BASIS)
  int familyType = ElementType::getParentType(e->getTypeForMSH());
  HierarchicalBasis *basis =
    HierarchicalBasis::create(fsName, familyType, order, minOrder);
  if(!basis) return;
  _addHierarchicalKeys(e, basis->getFunctions(), typeKeys, entityKeys, coord,
                       returnCoord);
  delete basis;
#else
  Msg::Error("Function space '%s' requires the hierarchical basis module",
             fsName.c_str());
#endif
}

GMSH_API int
gmsh::model::mesh::getNumberOfKeys(const int elementType,
                                   const std::string &functionSpaceType)
{
  if(!_checkInit()) return 0;
  int numberOfKeys = 0;
  int basisOrder = 0;
  std::string fsName = "";
  int numComponents = 0;
  int minOrder = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, basisOrder,
                            numComponents, &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return 0;
  }
  if(!_checkTHexFunctionSpace(elementType, fsName, basisOrder)) return 0;

  int familyType = ElementType::getParentType(elementType);

  if(_isLagrange(fsName)) {
    const nodalBasis *basis(nullptr);
    if(basisOrder == -1) { // isoparametric
      basis = BasisFactory::getNodalBasis(elementType);
    }
    else {
      int newType = ElementType::getType(familyType, basisOrder, false);
      basis = BasisFactory::getNodalBasis(newType);
    }
    if(!basis) {
      Msg::Error("No Lagrange basis for elements of type %d", elementType);
      return 0;
    }
    numberOfKeys = basis->getNumShapeFunctions();
  }
  else {
#if defined(HAVE_HIERARCHICAL_BASIS)
    HierarchicalBasis *basis =
      HierarchicalBasis::create(fsName, familyType, basisOrder, minOrder);
    if(!basis) return 0;
    numberOfKeys = basis->getNumFunctions();
    delete basis;
#else
    Msg::Error("Function space '%s' requires the hierarchical basis module",
               fsName.c_str());
#endif
  }
  return numberOfKeys;
}

GMSH_API void gmsh::model::mesh::getKeysInformation(
  const std::vector<int> &typeKeys, const std::vector<std::size_t> &entityKeys,
  const int elementType, const std::string &functionSpaceType,
  gmsh::vectorpair &infoKeys)
{
  if(!_checkInit()) return;
  infoKeys.clear();
  int basisOrder = 0;
  std::string fsName = "";
  int numComponents = 0;
  int minOrder = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, basisOrder,
                            numComponents, &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return;
  }
  if(!_checkTHexFunctionSpace(elementType, fsName, basisOrder)) return;

  if(typeKeys.size() != entityKeys.size()) {
    Msg::Error("The size of 'typeKeys' is different from the size of "
               "'entityKeys' ('%zu', '%zu')",
               typeKeys.size(), entityKeys.size());
    return;
  }

  int familyType = ElementType::getParentType(elementType);

  if(_isLagrange(fsName)) {
    const nodalBasis *basis(nullptr);
    if(basisOrder == -1) { // isoparametric
      basis = BasisFactory::getNodalBasis(elementType);
    }
    else {
      int newType = ElementType::getType(familyType, basisOrder, false);
      basis = BasisFactory::getNodalBasis(newType);
    }
    if(!basis) {
      Msg::Error("No Lagrange basis for elements of type %d", elementType);
      return;
    }
    std::size_t numberOfKeys = basis->getNumShapeFunctions();
    std::size_t numberOfBubble = basis->getNumBubbleShapeFunctions();
    int dim = ElementType::getDimension(elementType);

    if(numberOfBubble > numberOfKeys) {
      Msg::Error("Number of bubble functions greater than number of keys");
      return;
    }

    infoKeys.reserve(typeKeys.size());
    for(size_t i = 0; i < typeKeys.size() / numberOfKeys; ++i) {
      for(size_t j = 0; j < numberOfKeys - numberOfBubble; ++j) {
        infoKeys.push_back(std::make_pair(0, basisOrder));
      }
      for(size_t j = 0; j < numberOfBubble; ++j) {
        infoKeys.push_back(std::make_pair(dim, basisOrder));
      }
    }
    return;
  }

#if defined(HAVE_HIERARCHICAL_BASIS)
  HierarchicalBasis *basis =
    HierarchicalBasis::create(fsName, familyType, basisOrder, minOrder);
  if(!basis) return;
  int numDofsPerElement = basis->getNumFunctions();
  std::vector<int> functionTypeInfo(numDofsPerElement);
  std::vector<int> orderInfo(numDofsPerElement);
  basis->getKeysInfo(functionTypeInfo, orderInfo);
  delete basis;
  std::size_t keySize = typeKeys.size();
  if(!keySize) return;
  // the keys of whole elements, as given by getKeys or getKeysForElement
  if(!numDofsPerElement || keySize % numDofsPerElement) {
    Msg::Error("The %zu keys are not those of elements of type %d in function "
               "space '%s' (%d keys per element)",
               keySize, elementType, functionSpaceType.c_str(),
               numDofsPerElement);
    return;
  }
  infoKeys.resize(keySize);
  std::size_t it = keySize / numDofsPerElement;
  for(std::size_t i = 0; i < it; i++) {
    size_t const1 = i * numDofsPerElement;
    for(int j = 0; j < numDofsPerElement; j++) {
      infoKeys[const1 + j] = std::make_pair(functionTypeInfo[j], orderInfo[j]);
    }
  }
#else
  Msg::Error("Function space '%s' requires the hierarchical basis module",
             fsName.c_str());
#endif
}

GMSH_API void gmsh::model::mesh::getBarycenters(
  const int elementType, const int tag, const bool fast, const bool primary,
  std::vector<double> &barycenters, const std::size_t task,
  const std::size_t numTasks)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  if(!numTasks) {
    Msg::Error("Number of tasks should be > 0");
    return;
  }
  if(!numElements) return;

  if(3 * numElements != barycenters.size()) {
    if(numTasks > 1)
      Msg::Warning("Barycenters should be preallocated if numTasks > 1");
    barycenters.resize(3 * numElements);
  }

  const size_t begin = (task * numElements) / numTasks;
  const size_t end = ((task + 1) * numElements) / numTasks;
  size_t o = 0;
  size_t idx = 3 * begin;
  if(fast) {
    for(std::size_t i = 0; i < entities.size(); i++) {
      for(std::size_t j = 0; j < elements[i].size(); j++) {
        if(o >= begin && o < end) {
          MElement *e = elements[i][j];
          SPoint3 p = e->fastBarycenter(primary);
          barycenters[idx++] = p[0];
          barycenters[idx++] = p[1];
          barycenters[idx++] = p[2];
        }
        o++;
      }
    }
  }
  else {
    for(std::size_t i = 0; i < entities.size(); i++) {
      for(std::size_t j = 0; j < elements[i].size(); j++) {
        if(o >= begin && o < end) {
          MElement *e = elements[i][j];
          SPoint3 p = e->barycenter(primary);
          barycenters[idx++] = p[0];
          barycenters[idx++] = p[1];
          barycenters[idx++] = p[2];
        }
        o++;
      }
    }
  }
}

static bool _getIntegrationInfo(const std::string &intType,
                                std::string &intName, int &intOrder)
{
  if(intType.substr(0, 14) == "CompositeGauss") {
    intName = "CompositeGauss";
    intOrder = atoi(intType.substr(14).c_str());
    return true;
  }
  else if(intType.substr(0, 5) == "Gauss") {
    intName = "Gauss";
    intOrder = atoi(intType.substr(5).c_str());
    return true;
  }
  return false;
}

GMSH_API void gmsh::model::mesh::getIntegrationPoints(
  const int elementType, const std::string &integrationType,
  std::vector<double> &localCoord, std::vector<double> &weights)
{
  if(!_checkInit()) return;
  localCoord.clear();
  weights.clear();
  // TEMPORARY-THEX: the rules of the study of the THex quadrature, under
  // temporary names (see THexTemporaryRules.h)
  if(THexTemporaryRules::level(integrationType) >= 0) {
    if(!THexTemporaryRules::get(elementType, integrationType, localCoord,
                                weights))
      Msg::Error("Quadrature type '%s' is one of the 4 rules of the THex "
                 "(TemporaryTHexA, TemporaryTHexB, TemporaryTHexLA, "
                 "TemporaryTHexLB): not available on element type %d",
                 integrationType.c_str(), elementType);
    return;
  }
  std::string intName = "";
  int intOrder = 0;
  if(!_getIntegrationInfo(integrationType, intName, intOrder) || intOrder < 0) {
    Msg::Error("Unknown quadrature type '%s'", integrationType.c_str());
    return;
  }
  // get quadrature info: on the THex, the rule on each piece between the
  // kinks of the basis (see GaussQuadratureTHex.cpp)
  int familyType = ElementType::getParentType(elementType);
  fullMatrix<double> pts;
  fullVector<double> wgs;
  if(THex::isTHex(elementType)) {
    // (once: the THex have rules of their own, see THexTemporaryRules.h)
    static std::atomic<bool> warned(false);
    if(!warned.exchange(true))
      Msg::Warning("Quadrature '%s' on the THex: the rule of order %d of gmsh "
                   "on each piece of the element between the kinks of its "
                   "basis (%d points on %s). The THex have 4 rules of their "
                   "own (temporary names): TemporaryTHexA (stiffness only), "
                   "TemporaryTHexB, TemporaryTHexLA and TemporaryTHexLB "
                   "(stiffness and loads)",
                   integrationType.c_str(), intOrder,
                   getNGQTHexPts(elementType, intOrder,
                                 intName == "Gauss" ? false : true),
                   THex::typeName(THex::classOfType(elementType)));
    gaussIntegration::getTHex(elementType, intOrder, pts, wgs,
                              intName == "Gauss" ? false : true);
  }
  else
    gaussIntegration::get(familyType, intOrder, pts, wgs,
                          intName == "Gauss" ? false : true);
  if(pts.size1() != wgs.size() || pts.size2() != 3) {
    Msg::Error("Wrong integration point format");
    return;
  }
  localCoord.resize(3 * pts.size1());
  weights.resize(pts.size1());
  for(int i = 0; i < pts.size1(); i++) {
    localCoord[3 * i] = pts(i, 0);
    localCoord[3 * i + 1] = pts(i, 1);
    localCoord[3 * i + 2] = pts(i, 2);
    weights[i] = wgs(i);
  }
}

GMSH_API void gmsh::model::mesh::preallocateBarycenters(
  const int elementType, std::vector<double> &barycenters, const int tag)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  barycenters.clear();
  if(!numElements) return;
  barycenters.resize(3 * numElements, 0);
}

GMSH_API void gmsh::model::mesh::getElementEdgeNodes(
  const int elementType, std::vector<std::size_t> &nodeTags, const int tag,
  const bool primary, const std::size_t task, const std::size_t numTasks)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  int familyType = ElementType::getParentType(elementType);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);
  std::size_t numElements = 0;
  int numEdgesPerEle = 0, numNodesPerEdge = 0;
  for(std::size_t i = 0; i < entities.size(); i++) {
    int n = elements[i].size();
    if(n && !numNodesPerEdge) {
      MElement *e = elements[i][0];
      numEdgesPerEle = e->getNumEdges();
      if(primary) { numNodesPerEdge = 2; }
      else {
        std::vector<MVertex *> v;
        // we could use e->getHighOrderEdge() here if we decide to remove
        // getEdgeVertices
        e->getEdgeVertices(0, v);
        numNodesPerEdge = v.size();
      }
    }
    numElements += n;
  }
  if(!numTasks) {
    Msg::Error("Number of tasks should be > 0");
    return;
  }
  if(!numElements || !numEdgesPerEle || !numNodesPerEdge) return;
  // the number of edges is fixed for a given element type, except for polygons
  // and polyhedra, for which the edges are counted element by element
  bool variable = (familyType == TYPE_POLYG || familyType == TYPE_POLYH);
  std::vector<std::size_t> nePrefix;
  if(variable) {
    nePrefix.reserve(numElements + 1);
    nePrefix.push_back(0);
    for(std::size_t i = 0; i < entities.size(); i++) {
      for(std::size_t j = 0; j < elements[i].size(); j++)
        nePrefix.push_back(nePrefix.back() + elements[i][j]->getNumEdges());
    }
  }
  std::size_t numEdges =
    variable ? nePrefix.back() : numEdgesPerEle * numElements;
  if(numEdges * numNodesPerEdge != nodeTags.size()) {
    if(numTasks > 1)
      Msg::Warning("Nodes should be preallocated if numTasks > 1");
    nodeTags.resize(numEdges * numNodesPerEdge);
  }
  const size_t begin = (task * numElements) / numTasks;
  const size_t end = ((task + 1) * numElements) / numTasks;
  size_t o = 0;
  size_t idx =
    numNodesPerEdge * (variable ? nePrefix[begin] : numEdgesPerEle * begin);
  for(std::size_t i = 0; i < entities.size(); i++) {
    for(std::size_t j = 0; j < elements[i].size(); j++) {
      if(o >= begin && o < end) {
        MElement *e = elements[i][j];
        if(variable) numEdgesPerEle = e->getNumEdges();
        for(int k = 0; k < numEdgesPerEle; k++) {
          std::vector<MVertex *> v;
          // we could use e->getHighOrderEdge() here if we decide to remove
          // getEdgeVertices
          e->getEdgeVertices(k, v);
          std::size_t N = primary ? 2 : v.size();
          for(std::size_t l = 0; l < N; l++) {
            nodeTags[idx++] = v[l]->getNum();
          }
        }
      }
      o++;
    }
  }
}

GMSH_API void gmsh::model::mesh::getElementFaceNodes(
  const int elementType, std::vector<std::size_t> &nodeTags,
  std::vector<int> &faceSizes, const int tag, const bool primary,
  const std::size_t task, const std::size_t numTasks)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  int familyType = ElementType::getParentType(elementType);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);

  // the nodes of face k of e: the high-order ones unless only the primary
  // nodes are asked for, or the element has no high-order faces (polyhedra)
  auto getFaceNodes = [&](MElement *e, int k, std::vector<MVertex *> &v) {
    v.clear();
    if(!primary) e->getFaceVertices(k, v);
    if(v.empty()) {
      MFace f = e->getFace(k);
      for(std::size_t l = 0; l < f.getNumVertices(); l++)
        v.push_back(f.getVertex(l));
    }
  };
  // faces and face nodes of e
  auto count = [&](MElement *e, std::size_t &nf, std::size_t &nn) {
    nf = e->getNumFaces();
    nn = 0;
    std::vector<MVertex *> v;
    for(std::size_t k = 0; k < nf; k++) {
      getFaceNodes(e, k, v);
      nn += v.size();
    }
  };

  // the numbers of faces and of face nodes are fixed for a given element type,
  // except for polygons and polyhedra, for which they are counted element by
  // element
  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  if(!numTasks) {
    Msg::Error("Number of tasks should be > 0");
    return;
  }
  if(!numElements) return;
  bool variable = (familyType == TYPE_POLYG || familyType == TYPE_POLYH);
  std::size_t nfConst = 0, nnConst = 0;
  std::vector<std::size_t> nfPrefix, nnPrefix;
  if(variable) {
    nfPrefix.reserve(numElements + 1);
    nnPrefix.reserve(numElements + 1);
    nfPrefix.push_back(0);
    nnPrefix.push_back(0);
    for(std::size_t i = 0; i < entities.size(); i++) {
      for(std::size_t j = 0; j < elements[i].size(); j++) {
        std::size_t nf, nn;
        count(elements[i][j], nf, nn);
        nfPrefix.push_back(nfPrefix.back() + nf);
        nnPrefix.push_back(nnPrefix.back() + nn);
      }
    }
  }
  else {
    for(std::size_t i = 0; i < entities.size(); i++) {
      if(elements[i].size()) {
        count(elements[i][0], nfConst, nnConst);
        break;
      }
    }
  }
  std::size_t numFaces = variable ? nfPrefix.back() : nfConst * numElements;
  std::size_t numNodes = variable ? nnPrefix.back() : nnConst * numElements;
  if(!numFaces) return;
  if(numNodes > nodeTags.size() || numFaces > faceSizes.size()) {
    if(numTasks > 1)
      Msg::Warning("Nodes and face sizes should be preallocated if numTasks > "
                   "1");
    nodeTags.resize(numNodes);
    faceSizes.resize(numFaces);
  }
  const size_t begin = (task * numElements) / numTasks;
  const size_t end = ((task + 1) * numElements) / numTasks;
  size_t o = 0;
  size_t idxN = variable ? nnPrefix[begin] : nnConst * begin;
  size_t idxF = variable ? nfPrefix[begin] : nfConst * begin;
  std::vector<MVertex *> v;
  for(std::size_t i = 0; i < entities.size(); i++) {
    for(std::size_t j = 0; j < elements[i].size(); j++) {
      if(o >= begin && o < end) {
        MElement *e = elements[i][j];
        int nf = e->getNumFaces();
        for(int k = 0; k < nf; k++) {
          getFaceNodes(e, k, v);
          faceSizes[idxF++] = (int)v.size();
          for(std::size_t l = 0; l < v.size(); l++)
            nodeTags[idxN++] = v[l]->getNum();
        }
      }
      o++;
    }
  }
}

GMSH_API void gmsh::model::mesh::getElementFaceNodesByType(
  const int elementType, const int faceType, std::vector<std::size_t> &nodeTags,
  const int tag, const bool primary, const std::size_t task,
  const std::size_t numTasks)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  int familyType = ElementType::getParentType(elementType);
  std::vector<_ElementsByType> elements =
    _getElementsByType(entities, elementType);

  // the nodes of face k of e if it has faceType primary nodes (see
  // getElementFaceNodes)
  auto getFaceNodes = [&](MElement *e, int k, std::vector<MVertex *> &v) {
    v.clear();
    MFace f = e->getFace(k);
    if((int)f.getNumVertices() != faceType) return false;
    if(!primary) e->getFaceVertices(k, v);
    if(v.empty())
      for(std::size_t l = 0; l < f.getNumVertices(); l++)
        v.push_back(f.getVertex(l));
    return true;
  };
  auto count = [&](MElement *e, std::size_t &nf, std::size_t &nn) {
    nf = nn = 0;
    std::vector<MVertex *> v;
    for(int k = 0; k < e->getNumFaces(); k++) {
      if(!getFaceNodes(e, k, v)) continue;
      nf++;
      nn += v.size();
    }
  };

  std::size_t numElements = 0;
  for(std::size_t i = 0; i < entities.size(); i++)
    numElements += elements[i].size();
  if(!numTasks) {
    Msg::Error("Number of tasks should be > 0");
    return;
  }
  if(!numElements) return;
  bool variable = (familyType == TYPE_POLYG || familyType == TYPE_POLYH);
  std::size_t nnConst = 0;
  std::vector<std::size_t> nnPrefix;
  if(variable) {
    nnPrefix.reserve(numElements + 1);
    nnPrefix.push_back(0);
    for(std::size_t i = 0; i < entities.size(); i++) {
      for(std::size_t j = 0; j < elements[i].size(); j++) {
        std::size_t nf, nn;
        count(elements[i][j], nf, nn);
        nnPrefix.push_back(nnPrefix.back() + nn);
      }
    }
  }
  else {
    for(std::size_t i = 0; i < entities.size(); i++) {
      if(elements[i].size()) {
        std::size_t nf;
        count(elements[i][0], nf, nnConst);
        break;
      }
    }
  }
  std::size_t numNodes = variable ? nnPrefix.back() : nnConst * numElements;
  if(!numNodes) return;
  if(numNodes > nodeTags.size()) {
    if(numTasks > 1)
      Msg::Warning("Nodes should be preallocated if numTasks > 1");
    nodeTags.resize(numNodes);
  }
  const size_t begin = (task * numElements) / numTasks;
  const size_t end = ((task + 1) * numElements) / numTasks;
  size_t o = 0;
  size_t idx = variable ? nnPrefix[begin] : nnConst * begin;
  std::vector<MVertex *> v;
  for(std::size_t i = 0; i < entities.size(); i++) {
    for(std::size_t j = 0; j < elements[i].size(); j++) {
      if(o >= begin && o < end) {
        MElement *e = elements[i][j];
        for(int k = 0; k < e->getNumFaces(); k++) {
          if(!getFaceNodes(e, k, v)) continue;
          for(std::size_t l = 0; l < v.size(); l++)
            nodeTags[idx++] = v[l]->getNum();
        }
      }
      o++;
    }
  }
}

GMSH_API void
gmsh::model::mesh::getGhostElements(const int partition,
                                    std::vector<std::size_t> &elementTags,
                                    std::vector<int> &partitions)
{
  if(!_checkInit()) return;
  elementTags.clear();
  partitions.clear();
  std::vector<std::pair<std::size_t, int>> ghosts;
  for(auto &g : GModel::current()->getGhostCells()) {
    if(g.second != partition) continue;
    // (not an element any more if the mesh was changed after partitioning)
    MElement *e = GModel::current()->getMeshElementByTag(g.first);
    if(e) ghosts.push_back(std::make_pair(g.first, e->getPartition()));
  }
  std::sort(ghosts.begin(), ghosts.end());
  for(auto &g : ghosts) {
    elementTags.push_back(g.first);
    partitions.push_back(g.second);
  }
}

GMSH_API void gmsh::model::mesh::setSize(const vectorpair &dimTags,
                                         const double size)
{
  if(!_checkInit()) return;
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    int dim = dimTags[i].first, tag = dimTags[i].second;
    if(dim == 0) {
      GVertex *gv = GModel::current()->getVertexByTag(tag);
      if(gv) gv->setPrescribedMeshSizeAtVertex(size);
    }
  }
}

GMSH_API void gmsh::model::mesh::getSizes(const vectorpair &dimTags,
                                          std::vector<double> &sizes)
{
  if(!_checkInit()) return;
  sizes.clear();
  if(dimTags.empty()) return;
  sizes.resize(dimTags.size(), 0.);
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    int dim = dimTags[i].first, tag = dimTags[i].second;
    if(dim == 0) {
      GVertex *gv = GModel::current()->getVertexByTag(tag);
      if(gv) {
        double s = gv->prescribedMeshSizeAtVertex();
        if(s != MAX_LC) sizes[i] = s;
      }
    }
  }
}

GMSH_API void gmsh::model::mesh::setSizeAtParametricPoints(
  const int dim, const int tag, const std::vector<double> &parametricCoord,
  const std::vector<double> &sizes)
{
  if(!_checkInit()) return;
  if(dim == 1) {
    GEdge *ge = GModel::current()->getEdgeByTag(tag);
    if(ge) ge->setMeshSizeParametric(parametricCoord, sizes);
  }
}

GMSH_API void gmsh::model::mesh::setSizeCallback(
  std::function<double(int, int, double, double, double, double)> callback)
{
  if(!_checkInit()) return;
  GModel::current()->lcCallback = callback;
}

GMSH_API void gmsh::model::mesh::removeSizeCallback()
{
  if(!_checkInit()) return;
  GModel::current()->lcCallback = nullptr;
}

GMSH_API void gmsh::model::mesh::setMetricCallback(
  std::function<void(int, int, double, double, double, double, double *)>
    callback)
{
  if(!_checkInit()) return;
  GModel::current()->metricCallback = callback;
}

GMSH_API void gmsh::model::mesh::removeMetricCallback()
{
  if(!_checkInit()) return;
  GModel::current()->metricCallback = nullptr;
}

GMSH_API void
gmsh::model::mesh::setTransfiniteCurve(const int tag, const int numNodes,
                                       const std::string &meshType,
                                       const double coef)
{
  if(!_checkInit()) return;
  // for compatibility with geo files, try both tag and -tag
  for(int sig = -1; sig <= 1; sig += 2) {
    int t = sig * tag;
    GEdge *ge = GModel::current()->getEdgeByTag(t);
    if(ge) {
      ge->meshAttributes.method = MESH_TRANSFINITE;
      ge->meshAttributes.nbPointsTransfinite = numNodes;
      int type = transfiniteCurveType(meshType);
      if(!type) {
        Msg::Warning("Unknown transfinite mesh type '%s'", meshType.c_str());
        type = 1;
      }
      ge->meshAttributes.typeTransfinite = type;
      ge->meshAttributes.coeffTransfinite =
        ge->meshAttributes.typeTransfinite > 4 ? coef : std::abs(coef);
      // in .geo file we use a negative tag to do this trick; it's a bad idea
      if(coef < 0 && ge->meshAttributes.typeTransfinite < 4)
        ge->meshAttributes.typeTransfinite *= -1;
    }
    else {
      if(t > 0) {
        Msg::Error("%s does not exist", _getEntityName(1, t).c_str());
        return;
      }
    }
  }
}

GMSH_API void
gmsh::model::mesh::setTransfiniteSurface(const int tag,
                                         const std::string &arrangement,
                                         const std::vector<int> &cornerTags)
{
  if(!_checkInit()) return;
  GFace *gf = GModel::current()->getFaceByTag(tag);
  if(!gf) {
    Msg::Error("%s does not exist", _getEntityName(2, tag).c_str());
    return;
  }
  gf->meshAttributes.method = MESH_TRANSFINITE;
  gf->meshAttributes.transfiniteArrangement =
    (arrangement == "Right")          ? 1 :
    (arrangement == "Left")           ? -1 :
    (arrangement == "AlternateRight") ? 2 :
    (arrangement == "AlternateLeft")  ? -2 :
    (arrangement == "Alternate")      ? 2 :
                                        -1;
  gf->meshAttributes.corners.clear();
  if(cornerTags.empty() || cornerTags.size() == 3 || cornerTags.size() == 4) {
    for(std::size_t j = 0; j < cornerTags.size(); j++) {
      GVertex *gv = GModel::current()->getVertexByTag(cornerTags[j]);
      if(gv) gf->meshAttributes.corners.push_back(gv);
    }
  }
}

GMSH_API void
gmsh::model::mesh::setTransfiniteVolume(const int tag,
                                        const std::vector<int> &cornerTags)
{
  if(!_checkInit()) return;
  GRegion *gr = GModel::current()->getRegionByTag(tag);
  if(!gr) {
    Msg::Error("%s does not exist", _getEntityName(3, tag).c_str());
    return;
  }
  gr->meshAttributes.method = MESH_TRANSFINITE;
  gr->meshAttributes.corners.clear();
  if(cornerTags.empty() || cornerTags.size() == 6 || cornerTags.size() == 8) {
    for(std::size_t i = 0; i < cornerTags.size(); i++) {
      GVertex *gv = GModel::current()->getVertexByTag(cornerTags[i]);
      if(gv) gr->meshAttributes.corners.push_back(gv);
    }
  }
}

int _eulerCharacteristic(GRegion *gr)
{
  std::set<GVertex *> vertices;
  std::set<GEdge *> edges;
  for(std::size_t _i = 0; _i < gr->faces().size(); ++_i) {
    GFace *gf = gr->faces()[_i];
    for(std::size_t j = 0; j < gf->edges().size(); ++j) {
      GEdge *ge = gf->edges()[j];
      edges.insert(ge);
      vertices.insert(ge->getBeginVertex());
      vertices.insert(ge->getEndVertex());
    }
  }
  int X = int(vertices.size()) - int(edges.size()) + int(gr->faces().size());
  return X;
}

GMSH_API void gmsh::model::mesh::setTransfiniteAutomatic(
  const vectorpair &dimTags, const double cornerAngle, const bool recombine)
{
#if defined(HAVE_MESH)
  if(!_checkInit()) return;
  Msg::Debug("setTransfiniteAutomatic() with cornerAngle=%.3f, recombine=%i",
             cornerAngle, int(recombine));

  // Collect all quad 4-sided faces (from given faces and volumes)
  std::set<GFace *> faces;
  if(dimTags.size() == 0) { // Empty dimTag => all faces
    std::vector<GEntity *> entities;
    GModel::current()->getEntities(entities, 2);
    for(std::size_t i = 0; i < entities.size(); i++) {
      GFace *gf = static_cast<GFace *>(entities[i]);
      if(gf->edges().size() == 4) { faces.insert(gf); }
    }
  }
  else {
    for(std::size_t i = 0; i < dimTags.size(); ++i) {
      if(dimTags[i].first == 2) {
        int tag = dimTags[i].second;
        GFace *gf = GModel::current()->getFaceByTag(tag);
        if(!gf) {
          Msg::Error("%s does not exist", _getEntityName(2, tag).c_str());
          return;
        }
        if(gf->edges().size() == 4) { faces.insert(gf); }
      }
      else if(dimTags[i].first == 3) {
        int tag = dimTags[i].second;
        GRegion *gr = GModel::current()->getRegionByTag(tag);
        if(!gr) {
          Msg::Error("%s does not exist", _getEntityName(3, tag).c_str());
          return;
        }
        for(GFace *gf : gr->faces()) {
          if(gf->edges().size() == 4) { faces.insert(gf); }
        }
      }
    }
  }

  // Build the chords, compute the averaged number of points on each chord,
  // assign the transfinite attributes
  bool okf = MeshSetTransfiniteFacesAutomatic(faces, cornerAngle, recombine);
  if(!okf) {
    Msg::Error("failed to automatically set transfinite faces");
    return;
  }

  // Collect the 6-sided volumes with Euler characteristic equal to 2 (ie ball)
  std::set<GRegion *> regions;
  if(dimTags.size() == 0) { // Empty dimTag => all faces
    std::vector<GEntity *> entities;
    GModel::current()->getEntities(entities, 3);
    for(std::size_t i = 0; i < entities.size(); i++) {
      GRegion *gr = static_cast<GRegion *>(entities[i]);
      if(gr->faces().size() == 6 && _eulerCharacteristic(gr) == 2) {
        regions.insert(gr);
      }
    }
  }
  else {
    for(std::size_t i = 0; i < dimTags.size(); ++i) {
      if(dimTags[i].first == 3) {
        int tag = dimTags[i].second;
        GRegion *gr = GModel::current()->getRegionByTag(tag);
        if(!gr) {
          Msg::Error("%s does not exist", _getEntityName(3, tag).c_str());
          return;
        }
        if(gr->faces().size() == 6 && _eulerCharacteristic(gr) == 2) {
          regions.insert(gr);
        }
      }
    }
  }

  std::size_t nr = 0;
  for(GRegion *gr : regions) {
    bool transfinite = true;
    for(GFace *gf : gr->faces()) {
      if(gf->meshAttributes.method != MESH_TRANSFINITE) {
        transfinite = false;
        break;
      }
    }
    if(transfinite) {
      gr->meshAttributes.method = MESH_TRANSFINITE;
      nr += 1;
    }
  }
  if(nr > 0)
    Msg::Debug("transfinite automatic: transfinite set on %li volumes", nr);
#else
  Msg::Error("setTransfiniteAutomatic requires the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::setRecombine(const int dim, const int tag,
                                              const double angle)
{
  if(!_checkInit()) return;
  if(dim == 2) {
    GFace *gf = GModel::current()->getFaceByTag(tag);
    if(!gf) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    gf->meshAttributes.recombine = 1;
    gf->meshAttributes.recombineAngle = angle;
  }
}

GMSH_API void gmsh::model::mesh::setSmoothing(const int dim, const int tag,
                                              const int val)
{
  if(!_checkInit()) return;
  if(dim == 2) {
    GFace *gf = GModel::current()->getFaceByTag(tag);
    if(!gf) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    gf->meshAttributes.transfiniteSmoothing = val;
  }
}

GMSH_API void gmsh::model::mesh::setReverse(const int dim, const int tag,
                                            const bool val)
{
  if(!_checkInit()) return;
  if(dim == 1) {
    GEdge *ge = GModel::current()->getEdgeByTag(tag);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    ge->meshAttributes.reverseMesh = val;
  }
  else if(dim == 2) {
    GFace *gf = GModel::current()->getFaceByTag(tag);
    if(!gf) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    gf->meshAttributes.reverseMesh = val;
  }
}

GMSH_API void gmsh::model::mesh::setAlgorithm(const int dim, const int tag,
                                              const int val)
{
  if(!_checkInit()) return;
  if(dim == 2) {
    GFace *gf = GModel::current()->getFaceByTag(tag);
    if(!gf) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    gf->setMeshingAlgo(val);
  }
}

GMSH_API void gmsh::model::mesh::setSizeFromBoundary(const int dim,
                                                     const int tag,
                                                     const int val)
{
  if(!_checkInit()) return;
  if(dim == 2) {
    GFace *gf = GModel::current()->getFaceByTag(tag);
    if(!gf) {
      Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
      return;
    }
    gf->meshAttributes.meshSizeFromBoundary = val;
  }
}

GMSH_API void gmsh::model::mesh::setCompound(const int dim,
                                             const std::vector<int> &tags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> ents;
  for(std::size_t i = 0; i < tags.size(); i++) {
    GEntity *ent = GModel::current()->getEntityByTag(dim, tags[i]);
    if(ent) { ents.push_back(ent); }
    else {
      Msg::Error("%s does not exist", _getEntityName(dim, tags[i]).c_str());
    }
  }
  for(std::size_t i = 0; i < ents.size(); i++) { ents[i]->compound = ents; }
}

GMSH_API void gmsh::model::mesh::setOutwardOrientation(const int tag)
{
  if(!_checkInit()) return;
  GRegion *gr = GModel::current()->getRegionByTag(tag);
  if(!gr) {
    Msg::Error("%s does not exist", _getEntityName(3, tag).c_str());
    return;
  }
  gr->setOutwardOrientationMeshConstraint();
}

GMSH_API void gmsh::model::mesh::removeConstraints(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  GModel::current()->getEntities(entities, dimTags);
  for(std::size_t i = 0; i < entities.size(); i++)
    entities[i]->resetMeshAttributes();
}

GMSH_API void gmsh::model::mesh::embed(const int dim,
                                       const std::vector<int> &tags,
                                       const int inDim, const int inTag)
{
  if(!_checkInit()) return;
  if(inDim == 2) {
    GFace *gf = GModel::current()->getFaceByTag(inTag);
    if(!gf) {
      Msg::Error("%s does not exist", _getEntityName(2, inTag).c_str());
      return;
    }
    for(std::size_t i = 0; i < tags.size(); i++) {
      if(dim == 0) {
        GVertex *gv = GModel::current()->getVertexByTag(tags[i]);
        if(!gv) {
          Msg::Error("%s does not exist", _getEntityName(0, tags[i]).c_str());
          return;
        }
        gf->addEmbeddedVertex(gv);
      }
      else if(dim == 1) {
        GEdge *ge = GModel::current()->getEdgeByTag(tags[i]);
        if(!ge) {
          Msg::Error("%s does not exist", _getEntityName(1, tags[i]).c_str());
          return;
        }
        gf->addEmbeddedEdge(ge);
      }
    }
  }
  else if(inDim == 3) {
    GRegion *gr = GModel::current()->getRegionByTag(inTag);
    if(!gr) {
      Msg::Error("%s does not exist", _getEntityName(3, inTag).c_str());
      return;
    }
    for(std::size_t i = 0; i < tags.size(); i++) {
      if(dim == 0) {
        GVertex *gv = GModel::current()->getVertexByTag(tags[i]);
        if(!gv) {
          Msg::Error("%s does not exist", _getEntityName(0, tags[i]).c_str());
          return;
        }
        gr->addEmbeddedVertex(gv);
      }
      else if(dim == 1) {
        GEdge *ge = GModel::current()->getEdgeByTag(tags[i]);
        if(!ge) {
          Msg::Error("%s does not exist", _getEntityName(1, tags[i]).c_str());
          return;
        }
        gr->addEmbeddedEdge(ge);
      }
      else if(dim == 2) {
        GFace *gf = GModel::current()->getFaceByTag(tags[i]);
        if(!gf) {
          Msg::Error("%s does not exist", _getEntityName(2, tags[i]).c_str());
          return;
        }
        gr->addEmbeddedFace(gf);
      }
    }
  }
}

GMSH_API void gmsh::model::mesh::removeEmbedded(const vectorpair &dimTags,
                                                const int rdim)
{
  if(!_checkInit()) return;
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    int dim = dimTags[i].first, tag = dimTags[i].second;
    if(dim == 2) {
      GFace *gf = GModel::current()->getFaceByTag(tag);
      if(!gf) {
        Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
        return;
      }
      if(rdim < 0 || rdim == 1) gf->embeddedEdges().clear();
      if(rdim < 0 || rdim == 0) gf->embeddedVertices().clear();
    }
    else if(dimTags[i].first == 3) {
      GRegion *gr = GModel::current()->getRegionByTag(tag);
      if(!gr) {
        Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
        return;
      }
      if(rdim < 0 || rdim == 2) gr->embeddedFaces().clear();
      if(rdim < 0 || rdim == 1) gr->embeddedEdges().clear();
      if(rdim < 0 || rdim == 0) gr->embeddedVertices().clear();
    }
  }
}

GMSH_API void gmsh::model::mesh::getEmbedded(const int dim, const int tag,
                                             vectorpair &dimTags)
{
  if(!_checkInit()) return;
  dimTags.clear();
  if(dim == 2) {
    GFace *gf = GModel::current()->getFaceByTag(tag);
    if(!gf) {
      Msg::Error("%s does not exist", _getEntityName(2, tag).c_str());
      return;
    }
    for(auto v : gf->embeddedVertices())
      dimTags.push_back(std::make_pair(v->dim(), v->tag()));
    for(auto e : gf->embeddedEdges())
      dimTags.push_back(std::make_pair(e->dim(), e->tag()));
  }
  else if(dim == 3) {
    GRegion *gr = GModel::current()->getRegionByTag(tag);
    if(!gr) {
      Msg::Error("%s does not exist", _getEntityName(3, tag).c_str());
      return;
    }
    for(auto v : gr->embeddedVertices())
      dimTags.push_back(std::make_pair(v->dim(), v->tag()));
    for(auto e : gr->embeddedEdges())
      dimTags.push_back(std::make_pair(e->dim(), e->tag()));
    for(auto f : gr->embeddedFaces())
      dimTags.push_back(std::make_pair(f->dim(), f->tag()));
  }
}

GMSH_API void
gmsh::model::mesh::reorderElements(const int elementType, const int tag,
                                   const std::vector<std::size_t> &ordering)
{
  if(!_checkInit()) return;
  int dim = ElementType::getDimension(elementType);
  std::map<int, std::vector<GEntity *>> typeEnt;
  _getEntitiesForElementTypes(dim, tag, typeEnt);
  const std::vector<GEntity *> &entities(typeEnt[elementType]);
  if(entities.empty()) {
    Msg::Error("No elements to reorder");
    return;
  }
  for(std::size_t i = 0; i < entities.size(); i++) {
    if(!entities[i]->reorder(elementType, ordering)) {
      Msg::Error("Could not reorder elements");
      return;
    }
  }
}

GMSH_API void gmsh::model::mesh::computeRenumbering(
  std::vector<std::size_t> &oldTags, std::vector<std::size_t> &newTags,
  const std::string &method, const std::vector<std::size_t> &elementTags)
{
  std::map<std::size_t, std::size_t> remap;
#if defined(HAVE_MESH)
  if(method == "RCMK")
    meshRenumber_Vertices_RCMK(elementTags, remap);
  else if(method == "Hilbert")
    meshRenumber_Vertices_Hilbert(elementTags, remap);
  else if(method == "Metis")
    meshRenumber_Vertices_Metis(elementTags, remap);
  else
    Msg::Error("Unknown renumbering method %s", method.c_str());
#else
  Msg::Error("Computing renumbering requires the mesh module");
#endif
  oldTags.reserve(remap.size());
  newTags.reserve(remap.size());
  for(auto r : remap) {
    oldTags.push_back(r.first);
    newTags.push_back(r.second);
  }
}

GMSH_API void
gmsh::model::mesh::renumberNodes(const std::vector<std::size_t> &oldTags,
                                 const std::vector<std::size_t> &newTags)
{
  if(!_checkInit()) return;
  if(oldTags.size() != newTags.size()) {
    Msg::Error("Invalid number of tags for node renumbering: %zu != %zu",
               oldTags.size(), newTags.size());
    return;
  }
  std::map<std::size_t, std::size_t> remap;
  for(std::size_t i = 0; i < oldTags.size(); i++)
    remap[oldTags[i]] = newTags[i];
  GModel::current()->renumberMeshVertices(remap);
  // the tags changed, which the labels show: what is drawn of the mesh is
  // built again
  CTX::instance()->meshChanged();
}

GMSH_API void
gmsh::model::mesh::renumberElements(const std::vector<std::size_t> &oldTags,
                                    const std::vector<std::size_t> &newTags)
{
  if(!_checkInit()) return;
  if(oldTags.size() != newTags.size()) {
    Msg::Error("Invalid number of tags for element renumbering: %zu != %zu",
               oldTags.size(), newTags.size());
    return;
  }
  std::map<std::size_t, std::size_t> remap;
  for(std::size_t i = 0; i < oldTags.size(); i++)
    remap[oldTags[i]] = newTags[i];
  GModel::current()->renumberMeshElements(remap);
  // the tags changed, which the labels show: what is drawn of the mesh is
  // built again
  CTX::instance()->meshChanged();
}

GMSH_API void
gmsh::model::mesh::setPeriodic(const int dim, const std::vector<int> &tags,
                               const std::vector<int> &tagsMaster,
                               const std::vector<double> &affineTransform)
{
  if(!_checkInit()) return;
  if(tags.size() != tagsMaster.size()) {
    Msg::Error("Incompatible number of tags and master tags for periodic mesh");
    return;
  }
  if(affineTransform.size() != 16) {
    Msg::Error("Wrong number of elements in affine transformation (%d != 16)",
               (int)affineTransform.size());
    return;
  }
  for(std::size_t i = 0; i < tags.size(); i++) {
    if(dim == 1) {
      GEdge *target = GModel::current()->getEdgeByTag(tags[i]);
      if(!target) {
        Msg::Error("%s does not exist", _getEntityName(dim, tags[i]).c_str());
        return;
      }
      GEdge *source = GModel::current()->getEdgeByTag(tagsMaster[i]);
      if(!source) {
        Msg::Error("%s does not exist",
                   _getEntityName(dim, tagsMaster[i]).c_str());
        return;
      }
      target->setMeshMaster(source, affineTransform);
    }
    else if(dim == 2) {
      GFace *target = GModel::current()->getFaceByTag(tags[i]);
      if(!target) {
        Msg::Error("%s does not exist", _getEntityName(dim, tags[i]).c_str());
        return;
      }
      GFace *source = GModel::current()->getFaceByTag(tagsMaster[i]);
      if(!source) {
        Msg::Error("%s does not exist",
                   _getEntityName(dim, tagsMaster[i]).c_str());
        return;
      }
      target->setMeshMaster(source, affineTransform);
    }
  }
}

GMSH_API void gmsh::model::mesh::getPeriodic(const int dim,
                                             const std::vector<int> &tags,
                                             std::vector<int> &tagsMaster)
{
  if(!_checkInit()) return;
  tagsMaster.clear();
  tagsMaster.reserve(tags.size());
  for(auto i : tags) {
    GEntity *ge = GModel::current()->getEntityByTag(dim, i);
    if(!ge) {
      Msg::Error("%s does not exist", _getEntityName(dim, i).c_str());
      return;
    }
    tagsMaster.push_back(ge->getMeshMaster()->tag());
  }
}

GMSH_API void gmsh::model::mesh::getPeriodicNodes(
  const int dim, const int tag, int &tagMaster,
  std::vector<std::size_t> &nodeTags, std::vector<std::size_t> &nodeTagsMaster,
  std::vector<double> &affineTransform, const bool includeHighOrderNodes)
{
  if(!_checkInit()) return;
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(ge->getMeshMaster() != ge) {
    tagMaster = ge->getMeshMaster()->tag();
    for(auto it = ge->correspondingVertices.begin();
        it != ge->correspondingVertices.end(); ++it) {
      nodeTags.push_back(it->first->getNum());
      nodeTagsMaster.push_back(it->second->getNum());
    }
    if(includeHighOrderNodes) {
      for(auto it = ge->correspondingHighOrderVertices.begin();
          it != ge->correspondingHighOrderVertices.end(); ++it) {
        nodeTags.push_back(it->first->getNum());
        nodeTagsMaster.push_back(it->second->getNum());
      }
    }
    affineTransform = ge->affineTransform;
  }
  else {
    tagMaster = tag;
    nodeTags.clear();
    nodeTagsMaster.clear();
    affineTransform.clear();
  }
}

GMSH_API void gmsh::model::mesh::getPeriodicKeys(
  const int elementType, const std::string &functionSpaceType, const int tag,
  int &tagMaster, std::vector<int> &typeKeys, std::vector<int> &typeKeysMaster,
  std::vector<std::size_t> &entityKeys,
  std::vector<std::size_t> &entityKeysMaster, std::vector<double> &coord,
  std::vector<double> &coordMaster, const bool returnCoord)
{
  if(!_checkInit()) return;
  typeKeys.clear();
  typeKeysMaster.clear();
  entityKeys.clear();
  entityKeysMaster.clear();
  coord.clear();
  coordMaster.clear();
  int order = 0, numComponents = 0;
  std::string fsName = "";
  int minOrder = 0;
  if(!_getFunctionSpaceInfo(functionSpaceType, fsName, order, numComponents,
                            &minOrder)) {
    Msg::Error("Unknown function space type '%s'", functionSpaceType.c_str());
    return;
  }
  int dim = ElementType::getDimension(elementType);
  GEntity *ge = GModel::current()->getEntityByTag(dim, tag);
  if(!ge) {
    Msg::Error("%s does not exist", _getEntityName(dim, tag).c_str());
    return;
  }
  if(ge->getMeshMaster() == ge) { // not periodic
    tagMaster = tag;
    return;
  }
  tagMaster = ge->getMeshMaster()->tag();

  if(_isLagrange(fsName)) {
    getKeys(elementType, functionSpaceType, typeKeys, entityKeys, coord, tag,
            returnCoord);
    typeKeysMaster = typeKeys;
    entityKeysMaster = entityKeys;
    coordMaster = coord;
    int nthreads = CTX::instance()->numThreads;
    if(!nthreads) nthreads = Msg::GetMaxThreads();
#pragma omp parallel for num_threads(nthreads)
    for(std::size_t i = 0; i < entityKeys.size(); i++) {
      MVertex *v = GModel::current()->getMeshVertexByTag(entityKeys[i]);
      MVertex *m = v ? _getMasterNode(ge, v) : nullptr;
      if(!m) {
        Msg::Warning("Unknown master node corresponding to node %zu",
                     entityKeys[i]);
        continue;
      }
      // a master node on a periodic entity (e.g. at a corner of a cell periodic
      // in several directions): the end of the chain of periodic entities
      m = _masterNode(m);
      entityKeysMaster[i] = m->getNum();
      if(returnCoord) {
        coordMaster[3 * i] = m->x();
        coordMaster[3 * i + 1] = m->y();
        coordMaster[3 * i + 2] = m->z();
      }
    }
    return;
  }

#if defined(HAVE_HIERARCHICAL_BASIS)
  // the keys of the elements of the entity, and the same keys with the master
  // nodes, edges and faces, following the chains of periodic entities: the
  // elements being oriented with the master nodes at the end of these chains
  // (see _orientation), the basis functions are the same
  if(dim != 1 && dim != 2) {
    Msg::Error("Periodic keys of hierarchical function spaces are only "
               "available on curves and surfaces");
    return;
  }
  int familyType = ElementType::getParentType(elementType);
  // on surfaces, the H(div) functions of the faces of the 3D elements
  bool faces3D = (dim == 2 && (fsName.substr(0, 12) == "HdivLegendre" ||
                               fsName.substr(0, 15) == "DivHdivLegendre"));
  HierarchicalBasis *basis = HierarchicalBasis::create(
    fsName,
    faces3D ? (familyType == TYPE_TRI ? TYPE_TET : TYPE_HEX) : familyType,
    order, minOrder);
  if(!basis) return;
  std::vector<HierarchicalBasis::Function> functions;
  for(auto &f : basis->getFunctions())
    if(!faces3D || (f.type == 2 && f.entity == 0)) functions.push_back(f);
  delete basis;

  periodicMaster master;
  master.entity = ge->getMeshMaster();
  // (on a curve, the edges of the elements are its mesh lines)
  if(dim == 2) {
    GModel *m = GModel::current();
    bool noLines = false;
    for(auto it = m->firstEdge(); it != m->lastEdge(); ++it) {
      if((*it)->lines.empty()) noLines = true;
      for(auto l : (*it)->lines)
        master.curves[MEdge(l->getVertex(0), l->getVertex(1))] = *it;
    }
    // the edges of a single element of the entity, if some curves have no mesh
    // lines
    if(noLines) {
      std::unordered_map<MEdge, int, MEdgeHash, MEdgeEqual> count;
      for(std::size_t j = 0; j < ge->getNumMeshElements(); j++) {
        MElement *e = ge->getMeshElement(j);
        for(int k = 0; k < e->getNumEdges(); k++) count[e->getEdge(k)]++;
      }
      for(auto &c : count)
        if(c.second == 1) master.boundary.insert(c.first);
    }
  }
  for(std::size_t j = 0; j < ge->getNumMeshElementsByType(familyType); j++) {
    MElement *e = ge->getMeshElementByType(familyType, j);
    master.nodes.clear();
    for(std::size_t k = 0; k < e->getNumVertices(); k++) {
      MVertex *v = e->getVertex(k), *m = _getMasterNode(ge, v);
      // nodes on the boundary of the entity, with the master of their entity
      if(!m && v->onWhat() && v->onWhat() != ge)
        m = _getMasterNode(v->onWhat(), v);
      if(!m) {
        Msg::Warning("Unknown master node corresponding to node %zu",
                     v->getNum());
        m = v;
      }
      master.nodes[v] = m;
    }
    _addHierarchicalKeys(e, functions, typeKeys, entityKeys, coord,
                         returnCoord);
    _addHierarchicalKeys(e, functions, typeKeysMaster, entityKeysMaster,
                         coordMaster, returnCoord, &master);
  }
#else
  Msg::Error("Function space '%s' requires the hierarchical basis module",
             fsName.c_str());
#endif
}

GMSH_API void
gmsh::model::mesh::getDuplicateNodes(std::vector<std::size_t> &nodeTags,
                                     const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  GModel *m = GModel::current();
  SBoundingBox3d bbox = m->bounds();
  double lc = bbox.empty() ? 1. : bbox.diag();
  double eps = lc * CTX::instance()->geom.tolerance;
  std::vector<GEntity *> entities;
  GModel::current()->getEntities(entities, dimTags);
  std::vector<MVertex *> vertices;
  for(std::size_t i = 0; i < entities.size(); i++) {
    vertices.insert(vertices.end(), entities[i]->mesh_vertices.begin(),
                    entities[i]->mesh_vertices.end());
  }
  MVertexRTree pos(eps);
  std::set<MVertex *, MVertexPtrLessThan> duplicates;
  pos.insert(vertices, true, &duplicates);
  for(auto n : duplicates) nodeTags.push_back(n->getNum());
}

GMSH_API void gmsh::model::mesh::removeDuplicateNodes(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  GModel::current()->getEntities(entities, dimTags);
  GModel::current()->removeDuplicateMeshVertices(
    CTX::instance()->geom.tolerance, entities);
  CTX::instance()->meshChanged();
}

GMSH_API void
gmsh::model::mesh::removeDuplicateElements(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  std::vector<GEntity *> entities;
  GModel::current()->getEntities(entities, dimTags);
  GModel::current()->removeDuplicateMeshElements(entities);
  CTX::instance()->meshChanged();
}

GMSH_API void
gmsh::model::mesh::setVisibility(const std::vector<size_t> &elementTags,
                                 const int value)
{
  if(!_checkInit()) return;
  for(auto t : elementTags) {
    MElement *e = GModel::current()->getMeshElementByTag(t);
    if(e) e->setVisibility(value);
  }
  // what is drawn of the mesh is built again
  CTX::instance()->meshChanged();
}

GMSH_API void
gmsh::model::mesh::getVisibility(const std::vector<size_t> &elementTags,
                                 std::vector<int> &values)
{
  if(!_checkInit()) return;
  values.clear();
  values.resize(elementTags.size(), 0);
  for(std::size_t i = 0; i < elementTags.size(); i++) {
    MElement *e = GModel::current()->getMeshElementByTag(elementTags[i]);
    if(e) values[i] = e->getVisibility();
  }
}

GMSH_API void gmsh::model::mesh::importStl()
{
  if(!_checkInit()) return;
  GModel *m = GModel::current();
  m->deleteMesh();
  for(auto it = m->firstFace(); it != m->lastFace(); it++) {
    (*it)->buildSTLTriangulation();
    (*it)->storeSTLAsMesh();
  }
  for(auto it = m->firstEdge(); it != m->lastEdge(); it++) {
    (*it)->storeSTLAsMesh();
  }
}

GMSH_API void gmsh::model::mesh::classifySurfaces(const double angle,
  std::vector<int> &oldSurfaceTags, std::vector<int> &newSurfaceTags,
  const bool boundary, const bool forReparametrization,
  const double curveAngle, const bool exportDiscrete)
{
  if(!_checkInit()) return;
  std::map<int, std::vector<int>> splitMap;
  GModel::current()->classifySurfaces(angle, boundary, forReparametrization,
                                      curveAngle, splitMap);
  oldSurfaceTags.clear();
  newSurfaceTags.clear();
  for(auto &kv : splitMap) {
    for(auto newTag : kv.second) {
      oldSurfaceTags.push_back(kv.first);
      newSurfaceTags.push_back(newTag);
    }
  }
  if(exportDiscrete) {
    // Warning: this clears GEO_Internals!
    GModel::current()->exportDiscreteGEOInternals();
  }
}

GMSH_API void gmsh::model::mesh::createGeometry(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  GModel::current()->createGeometryOfDiscreteEntities(dimTags);
}

GMSH_API void gmsh::model::mesh::createTopology(const bool makeSimplyConnected,
                                                const bool exportDiscrete)
{
  if(!_checkInit()) return;

  if(makeSimplyConnected) {
    GModel::current()->makeDiscreteRegionsSimplyConnected();
    GModel::current()->makeDiscreteFacesSimplyConnected();
  }
  GModel::current()->createTopologyFromMesh();
  if(exportDiscrete) {
    // Warning: this clears GEO_Internals!
    GModel::current()->exportDiscreteGEOInternals();
  }
}

GMSH_API void gmsh::model::mesh::addHomologyRequest(
  const std::string &type, const std::vector<int> &domainTags,
  const std::vector<int> &subdomainTags, const std::vector<int> &dims)
{
  if(!_checkInit()) return;
  GModel::current()->addHomologyRequest(type, domainTags, subdomainTags, dims);
}

GMSH_API void gmsh::model::mesh::clearHomologyRequests()
{
  if(!_checkInit()) return;
  GModel::current()->clearHomologyRequests();
}

GMSH_API void gmsh::model::mesh::computeHomology(vectorpair &dimTags)
{
  if(!_checkInit()) return;
  GModel::current()->computeHomology(dimTags);
}

// gmsh::model::mesh::field

GMSH_API int gmsh::model::mesh::field::add(const std::string &fieldType,
                                           const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
#if defined(HAVE_MESH)
  if(outTag < 0) { outTag = GModel::current()->getFields()->newId(); }
  if(!GModel::current()->getFields()->newField(outTag, fieldType)) {
    Msg::Error("Cannot add Field %i of type '%s'", outTag, fieldType.c_str());
    return -1;
  }
#if defined(HAVE_FLTK)
  if(FlGui::available()) FlGui::instance()->updateFields();
#endif
#else
  Msg::Error("Fields require the mesh module");
#endif
  return outTag;
}

GMSH_API void gmsh::model::mesh::field::remove(const int tag)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  GModel::current()->getFields()->deleteField(tag);
#if defined(HAVE_FLTK)
  if(FlGui::available()) FlGui::instance()->updateFields();
#endif
#else
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::list(std::vector<int> &tags)
{
  if(!_checkInit()) return;
  tags.clear();
#if defined(HAVE_MESH)
  FieldManager &fields = *GModel::current()->getFields();
  for(auto it = fields.begin(); it != fields.end(); it++) {
    tags.push_back(it->first);
  }
#else
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::getType(const int tag,
                                                std::string &fieldType)
{
  if(!_checkInit()) return;
  fieldType.clear();
#if defined(HAVE_MESH)
  Field *field = GModel::current()->getFields()->get(tag);
  if(!field) {
    Msg::Error("Unknown field %i", tag);
    return;
  }
  fieldType = field->getName();
#else
  Msg::Error("Fields require the mesh module");
#endif
}

#if defined(HAVE_MESH)
static FieldOption *_getFieldOption(const int tag, const std::string &option)
{
  Field *field = GModel::current()->getFields()->get(tag);
  if(!field) {
    Msg::Error("Unknown field %i", tag);
    return nullptr;
  }
  FieldOption *o = field->options[option];
  if(!o) {
    Msg::Error("Unknown option '%s' in field %i of type '%s'", option.c_str(),
               tag, field->getName());
    return nullptr;
  }
  return o;
}
#endif

GMSH_API void gmsh::model::mesh::field::setNumber(const int tag,
                                                  const std::string &option,
                                                  const double value)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  FieldOption *o = _getFieldOption(tag, option);
  if(!o) return;
  if(o->getType() != FIELD_OPTION_DOUBLE && o->getType() != FIELD_OPTION_INT &&
     o->getType() != FIELD_OPTION_BOOL) {
    Msg::Warning("Field option '%s' is not a number", option.c_str());
  }
  o->numericalValue(value);
#else
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::getNumber(const int tag,
                                                  const std::string &option,
                                                  double &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  FieldOption *o = _getFieldOption(tag, option);
  if(!o) { return; }
  if(o->getType() != FIELD_OPTION_DOUBLE && o->getType() != FIELD_OPTION_INT &&
     o->getType() != FIELD_OPTION_BOOL) {
    Msg::Warning("Field option '%s' is not a number", option.c_str());
  }
  value = o->numericalValue();
#else
  value = 0.;
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::setString(const int tag,
                                                  const std::string &option,
                                                  const std::string &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  FieldOption *o = _getFieldOption(tag, option);
  if(!o) return;
  if(o->getType() != FIELD_OPTION_STRING && o->getType() != FIELD_OPTION_PATH) {
    Msg::Warning("Field option '%s' is not a string", option.c_str());
  }
  o->string(value);
#else
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::getString(const int tag,
                                                  const std::string &option,
                                                  std::string &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  FieldOption *o = _getFieldOption(tag, option);
  if(!o) { return; }
  if(o->getType() != FIELD_OPTION_STRING && o->getType() != FIELD_OPTION_PATH) {
    Msg::Warning("Field option '%s' is not a string", option.c_str());
  }
  value = o->string();
#else
  value.clear();
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void
gmsh::model::mesh::field::setNumbers(const int tag, const std::string &option,
                                     const std::vector<double> &values)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  FieldOption *o = _getFieldOption(tag, option);
  if(!o) return;
  if(o->getType() == FIELD_OPTION_LIST) {
    std::list<int> vl;
    for(std::size_t i = 0; i < values.size(); i++) vl.push_back((int)values[i]);
    o->list(vl);
  }
  else {
    if(o->getType() != FIELD_OPTION_LIST_DOUBLE) {
      Msg::Warning("Field option '%s' is not a list", option.c_str());
    }
    std::list<double> vl;
    for(std::size_t i = 0; i < values.size(); i++) vl.push_back(values[i]);
    o->listdouble(vl);
  }
#else
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::getNumbers(const int tag,
                                                   const std::string &option,
                                                   std::vector<double> &values)
{
  if(!_checkInit()) return;
  values.clear();
#if defined(HAVE_MESH)
  FieldOption *o = _getFieldOption(tag, option);
  if(!o) { return; }
  if(o->getType() == FIELD_OPTION_LIST) {
    std::list<int> vl = o->list();
    for(auto i : vl) values.push_back(i);
  }
  else {
    if(o->getType() != FIELD_OPTION_LIST_DOUBLE) {
      Msg::Warning("Field option '%s' is not a list", option.c_str());
    }
    std::list<double> vl = o->listdouble();
    for(auto d : vl) values.push_back(d);
  }
#else
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::setAsBackgroundMesh(const int tag)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  GModel::current()->getFields()->setBackgroundFieldId(tag);
#else
  Msg::Error("Fields require the mesh module");
#endif
}

GMSH_API void gmsh::model::mesh::field::setAsBoundaryLayer(const int tag)
{
  if(!_checkInit()) return;
#if defined(HAVE_MESH)
  GModel::current()->getFields()->addBoundaryLayerFieldId(tag);
#else
  Msg::Error("Fields require the mesh module");
#endif
}

// gmsh::model::geo

GMSH_API int gmsh::model::geo::addPoint(const double x, const double y,
                                        const double z, const double meshSize,
                                        const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  double xx = CTX::instance()->geom.scalingFactor * x;
  double yy = CTX::instance()->geom.scalingFactor * y;
  double zz = CTX::instance()->geom.scalingFactor * z;
  double lc = CTX::instance()->geom.scalingFactor * meshSize;
  GModel::current()->getGEOInternals()->addVertex(outTag, xx, yy, zz, lc);
  return outTag;
}

GMSH_API int gmsh::model::geo::addLine(const int startTag, const int endTag,
                                       const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addLine(outTag, startTag, endTag);
  return outTag;
}

GMSH_API int gmsh::model::geo::addCircleArc(const int startTag,
                                            const int centerTag,
                                            const int endTag, const int tag,
                                            const double nx, const double ny,
                                            const double nz)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addCircleArc(
    outTag, startTag, centerTag, endTag, nx, ny, nz);
  return outTag;
}

GMSH_API int gmsh::model::geo::addEllipseArc(
  const int startTag, const int centerTag, const int majorTag, const int endTag,
  const int tag, const double nx, const double ny, const double nz)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addEllipseArc(
    outTag, startTag, centerTag, majorTag, endTag, nx, ny, nz);
  return outTag;
}

GMSH_API int gmsh::model::geo::addSpline(const std::vector<int> &pointTags,
                                         const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addSpline(outTag, pointTags);
  return outTag;
}

GMSH_API int gmsh::model::geo::addBSpline(const std::vector<int> &pointTags,
                                          const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addBSpline(outTag, pointTags);
  return outTag;
}

GMSH_API int gmsh::model::geo::addBezier(const std::vector<int> &pointTags,
                                         const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addBezier(outTag, pointTags);
  return outTag;
}

GMSH_API int gmsh::model::geo::addPolyline(const std::vector<int> &pointTags,
                                           const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addLine(outTag, pointTags);
  return outTag;
}

GMSH_API int
gmsh::model::geo::addCompoundSpline(const std::vector<int> &curveTags,
                                    const int numIntervals, const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addCompoundSpline(outTag, curveTags,
                                                          numIntervals);
  return outTag;
}

GMSH_API int
gmsh::model::geo::addCompoundBSpline(const std::vector<int> &curveTags,
                                     const int numIntervals, const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addCompoundBSpline(outTag, curveTags,
                                                           numIntervals);
  return outTag;
}

GMSH_API int gmsh::model::geo::addCurveLoop(const std::vector<int> &curveTags,
                                            const int tag, const bool reorient)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addCurveLoop(outTag, curveTags,
                                                     reorient);
  return outTag;
}

GMSH_API void gmsh::model::geo::addCurveLoops(const std::vector<int> &curveTags,
                                              std::vector<int> &tags)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->addCurveLoops(curveTags, tags);
}

GMSH_API int gmsh::model::geo::addPlaneSurface(const std::vector<int> &wireTags,
                                               const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addPlaneSurface(outTag, wireTags);
  return outTag;
}

GMSH_API int
gmsh::model::geo::addSurfaceFilling(const std::vector<int> &wireTags,
                                    const int tag, const int sphereCenterTag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addSurfaceFilling(outTag, wireTags,
                                                          sphereCenterTag);
  return outTag;
}

GMSH_API int
gmsh::model::geo::addSurfaceLoop(const std::vector<int> &surfaceTags,
                                 const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addSurfaceLoop(outTag, surfaceTags);
  return outTag;
}

GMSH_API int gmsh::model::geo::addVolume(const std::vector<int> &shellTags,
                                         const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  GModel::current()->getGEOInternals()->addVolume(outTag, shellTags);
  return outTag;
}

GMSH_API int gmsh::model::geo::addGeometry(
  const std::string &geometry, const std::vector<double> &numbers,
  const std::vector<std::string> &strings, const int tag)
{
  int t = tag;
  if(t < 0) t = gmshSurface::maxTag() + 1;

  if(geometry == "ParametricSurface") {
    if(strings.size() == 3)
      gmshParametricSurface::NewParametricSurface(
        t, strings[0].c_str(), strings[1].c_str(), strings[2].c_str());
    else
      Msg::Error("Parametric surface definition requires 3 strings "
                 "(3 expressions to compute the coordinates)");
  }
  else if(geometry == "Sphere") {
    if(numbers.size() == 4)
      gmshSphere::NewSphere(t, numbers[0], numbers[1], numbers[2], numbers[3]);
    else
      Msg::Error("Sphere definition requires 4 numbers (3 coordinates "
                 "of the center and the radius)");
  }
  else if(geometry == "PolarSphere") {
    if(numbers.size() == 4)
      gmshPolarSphere::NewPolarSphere(t, numbers[0], numbers[1], numbers[2],
                                      numbers[3]);
    else
      Msg::Error("Polar sphere definition requires 4 numbers (3 coordinates "
                 "of the center and the radius)");
  }
  else {
    Msg::Error("Unknown geometry '%s'", geometry.c_str());
    return 0;
  }
  return t;
}

GMSH_API int
gmsh::model::geo::addPointOnGeometry(const int geometryTag, const double x,
                                     const double y, const double z,
                                     const double meshSize, const int tag)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  double xx = CTX::instance()->geom.scalingFactor * x;
  double yy = CTX::instance()->geom.scalingFactor * y;
  // double zz = CTX::instance()->geom.scalingFactor * z;
  double lc = CTX::instance()->geom.scalingFactor * meshSize;
  gmshSurface *s = gmshSurface::getSurface(geometryTag);
  if(s) {
    GModel::current()->getGEOInternals()->addVertex(outTag, xx, yy, s, lc);
    return outTag;
  }
  else {
    return 0;
  }
}

static ExtrudeParams *_getExtrudeParams(const std::vector<int> &numElements,
                                        const std::vector<double> &heights,
                                        const bool recombine)
{
  ExtrudeParams *e = nullptr;
  if(numElements.size()) {
    e = new ExtrudeParams();
    e->mesh.ExtrudeMesh = true;
    e->mesh.NbElmLayer = numElements;
    e->mesh.hLayer = heights;
    if(e->mesh.hLayer.empty()) {
      e->mesh.NbLayer = numElements.size();
      for(int i = 0; i < e->mesh.NbLayer; i++) {
        e->mesh.hLayer.push_back((i + 1.) / e->mesh.NbLayer);
      }
    }
    else {
      e->mesh.NbLayer = heights.size();
    }
    e->mesh.Recombine = recombine;
  }
  return e;
}

GMSH_API void gmsh::model::geo::extrude(const vectorpair &dimTags,
                                        const double dx, const double dy,
                                        const double dz, vectorpair &outDimTags,
                                        const std::vector<int> &numElements,
                                        const std::vector<double> &heights,
                                        const bool recombine)
{
  if(!_checkInit()) return;
  outDimTags.clear();
  ExtrudeParams *e = _getExtrudeParams(numElements, heights, recombine);
  GModel::current()->getGEOInternals()->extrude(dimTags, dx, dy, dz, outDimTags,
                                                e);
  if(e) delete e;
}

GMSH_API void gmsh::model::geo::revolve(
  const vectorpair &dimTags, const double x, const double y, const double z,
  const double ax, const double ay, const double az, const double angle,
  vectorpair &outDimTags, const std::vector<int> &numElements,
  const std::vector<double> &heights, const bool recombine)
{
  if(!_checkInit()) return;
  outDimTags.clear();
  ExtrudeParams *e = _getExtrudeParams(numElements, heights, recombine);
  GModel::current()->getGEOInternals()->revolve(dimTags, x, y, z, ax, ay, az,
                                                angle, outDimTags, e);
  if(e) delete e;
}

GMSH_API void gmsh::model::geo::twist(
  const vectorpair &dimTags, const double x, const double y, const double z,
  const double dx, const double dy, const double dz, const double ax,
  const double ay, const double az, const double angle, vectorpair &outDimTags,
  const std::vector<int> &numElements, const std::vector<double> &heights,
  const bool recombine)
{
  _checkInit();
  outDimTags.clear();
  ExtrudeParams *e = _getExtrudeParams(numElements, heights, recombine);
  GModel::current()->getGEOInternals()->twist(dimTags, x, y, z, dx, dy, dz, ax,
                                              ay, az, angle, outDimTags, e);
  if(e) delete e;
}

GMSH_API void gmsh::model::geo::extrudeBoundaryLayer(
  const vectorpair &dimTags, vectorpair &outDimTags,
  const std::vector<int> &numElements, const std::vector<double> &heights,
  const bool recombine, const bool second, const int viewIndex)
{
  if(!_checkInit()) return;
  outDimTags.clear();
  ExtrudeParams *e = _getExtrudeParams(numElements, heights, recombine);
  if(!e) {
    Msg::Error("Element layers are required for boundary layer extrusion");
    return;
  }
  e->mesh.BoundaryLayerIndex = second ? 1 : 0;
  e->mesh.ViewIndex = viewIndex;
  GModel::current()->getGEOInternals()->boundaryLayer(dimTags, outDimTags, e);
  delete e;
}

GMSH_API void gmsh::model::geo::translate(const vectorpair &dimTags,
                                          const double dx, const double dy,
                                          const double dz)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->translate(dimTags, dx, dy, dz);
}

GMSH_API void gmsh::model::geo::rotate(const vectorpair &dimTags,
                                       const double x, const double y,
                                       const double z, const double ax,
                                       const double ay, const double az,
                                       const double angle)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->rotate(dimTags, x, y, z, ax, ay, az,
                                               angle);
}

GMSH_API void gmsh::model::geo::dilate(const vectorpair &dimTags,
                                       const double x, const double y,
                                       const double z, const double a,
                                       const double b, const double c)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->dilate(dimTags, x, y, z, a, b, c);
}

GMSH_API void gmsh::model::geo::mirror(const vectorpair &dimTags,
                                       const double a, const double b,
                                       const double c, const double d)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->symmetry(dimTags, a, b, c, d);
}

// will be deprecated
GMSH_API void gmsh::model::geo::symmetrize(const vectorpair &dimTags,
                                           const double a, const double b,
                                           const double c, const double d)
{
  gmsh::model::geo::mirror(dimTags, a, b, c, d);
}

GMSH_API void gmsh::model::geo::copy(const vectorpair &dimTags,
                                     vectorpair &outDimTags)
{
  if(!_checkInit()) return;
  outDimTags.clear();
  GModel::current()->getGEOInternals()->copy(dimTags, outDimTags);
}

GMSH_API void gmsh::model::geo::remove(const vectorpair &dimTags,
                                       const bool recursive)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->remove(dimTags, recursive);
}

GMSH_API void gmsh::model::geo::removeAllDuplicates()
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->removeAllDuplicates();
}

GMSH_API void gmsh::model::geo::splitCurve(const int tag,
                                           const std::vector<int> &pointTags,
                                           std::vector<int> &curveTags)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->splitCurve(tag, pointTags, curveTags);
}

GMSH_API int gmsh::model::geo::getMaxTag(const int dim)
{
  if(!_checkInit()) return -1;
  return GModel::current()->getGEOInternals()->getMaxTag(dim);
}

GMSH_API void gmsh::model::geo::setMaxTag(const int dim, const int maxTag)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->setMaxTag(dim, maxTag);
}

GMSH_API int gmsh::model::geo::addPhysicalGroup(const int dim,
                                                const std::vector<int> &tags,
                                                const int tag,
                                                const std::string &name)
{
  if(!_checkInit()) return -1;
  int outTag = tag;
  if(outTag < 0)
    outTag = GModel::current()->getGEOInternals()->getMaxPhysicalTag() + 1;
  GModel::current()->getGEOInternals()->modifyPhysicalGroup(dim, outTag, 0,
                                                            tags);
  if(!name.empty()) GModel::current()->setPhysicalName(name, dim, outTag);
  return outTag;
}

GMSH_API void gmsh::model::geo::removePhysicalGroups(const vectorpair &dimTags)
{
  if(!_checkInit()) return;
  if(dimTags.empty()) {
    GModel::current()->getGEOInternals()->resetPhysicalGroups();
  }
  else {
    for(std::size_t i = 0; i < dimTags.size(); i++) {
      std::vector<int> tags; // empty to delete the group
      GModel::current()->getGEOInternals()->modifyPhysicalGroup(
        dimTags[i].first, dimTags[i].second, 2, tags);
    }
  }
}

GMSH_API void gmsh::model::geo::synchronize()
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->synchronize(GModel::current());
}

// gmsh::model::geo::mesh

GMSH_API void
gmsh::model::geo::mesh::setTransfiniteCurve(const int tag, const int nPoints,
                                            const std::string &meshType,
                                            const double coef)
{
  if(!_checkInit()) return;
  int type = transfiniteCurveType(meshType);
  if(!type) {
    Msg::Warning("Unknown transfinite mesh type '%s'", meshType.c_str());
    type = 1;
  }
  // the sign of the coefficient of laws 1 to 3 reverses them, as a negative
  // tag in a .geo file; the one of the size laws stays in the coefficient
  double c = (type > 4) ? coef : std::abs(coef);
  if(coef < 0 && type < 4) type = -type;

  // for compatibility with geo files, try both tag and -tag
  bool found = false;
  for(int sig = -1; sig <= 1; sig += 2)
    if(GModel::current()->getGEOInternals()->setTransfiniteLine(
         sig * tag, nPoints, type, c))
      found = true;
  if(!found) Msg::Warning("Unknown GEO curve %d", tag);
}

GMSH_API void gmsh::model::geo::mesh::setTransfiniteSurface(
  const int tag, const std::string &arrangement,
  const std::vector<int> &cornerTags)
{
  if(!_checkInit()) return;
  int t = (arrangement == "Right")          ? 1 :
          (arrangement == "Left")           ? -1 :
          (arrangement == "AlternateRight") ? 2 :
          (arrangement == "AlternateLeft")  ? -2 :
          (arrangement == "Alternate")      ? 2 :
                                              -1;
  if(!GModel::current()->getGEOInternals()->setTransfiniteSurface(tag, t,
                                                                  cornerTags))
    Msg::Warning("Unknown GEO surface %d", tag);
}

GMSH_API void
gmsh::model::geo::mesh::setTransfiniteVolume(const int tag,
                                             const std::vector<int> &cornerTags)
{
  if(!_checkInit()) return;
  if(!GModel::current()->getGEOInternals()->setTransfiniteVolume(tag,
                                                                 cornerTags))
    Msg::Warning("Unknown GEO volume %d", tag);
}

GMSH_API void gmsh::model::geo::mesh::setRecombine(const int dim, const int tag,
                                                   const double angle)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->setRecombine(dim, tag, angle);
}

GMSH_API void gmsh::model::geo::mesh::setSmoothing(const int dim, const int tag,
                                                   const int val)
{
  if(!_checkInit()) return;
  if(dim == 2) { GModel::current()->getGEOInternals()->setSmoothing(tag, val); }
}

GMSH_API void gmsh::model::geo::mesh::setReverse(const int dim, const int tag,
                                                 const bool val)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->setReverseMesh(dim, tag, val);
}

GMSH_API void gmsh::model::geo::mesh::setAlgorithm(const int dim, const int tag,
                                                   const int val)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->setMeshAlgorithm(dim, tag, val);
}

GMSH_API void gmsh::model::geo::mesh::setSizeFromBoundary(const int dim,
                                                          const int tag,
                                                          const int val)
{
  if(!_checkInit()) return;
  GModel::current()->getGEOInternals()->setMeshSizeFromBoundary(dim, tag, val);
}

GMSH_API void gmsh::model::geo::mesh::setSize(const vectorpair &dimTags,
                                              const double size)
{
  if(!_checkInit()) return;
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    int dim = dimTags[i].first, tag = dimTags[i].second;
    GModel::current()->getGEOInternals()->setMeshSize(dim, tag, size);
  }
}

// gmsh::model::occ

static void _createOcc()
{
  if(!GModel::current()->getOCCInternals())
    GModel::current()->createOCCInternals();
}

GMSH_API int gmsh::model::occ::addPoint(const double x, const double y,
                                        const double z, const double meshSize,
                                        const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addVertex(outTag, x, y, z, meshSize);
  return outTag;
}

GMSH_API int gmsh::model::occ::addLine(const int startTag, const int endTag,
                                       const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addLine(outTag, startTag, endTag);
  return outTag;
}

GMSH_API int gmsh::model::occ::addCircleArc(const int startTag,
                                            const int middleTag,
                                            const int endTag, const int tag,
                                            const bool center)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addCircleArc(outTag, startTag,
                                                     middleTag, endTag, center);
  return outTag;
}

GMSH_API int gmsh::model::occ::addCircle(const double x, const double y,
                                         const double z, const double r,
                                         const int tag, const double angle1,
                                         const double angle2,
                                         const std::vector<double> &zAxis,
                                         const std::vector<double> &xAxis)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addCircle(outTag, x, y, z, r, angle1,
                                                  angle2, zAxis, xAxis);
  return outTag;
}

GMSH_API int gmsh::model::occ::addEllipseArc(const int startTag,
                                             const int centerTag,
                                             const int majorTag,
                                             const int endTag, const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addEllipseArc(
    outTag, startTag, centerTag, majorTag, endTag);
  return outTag;
}

GMSH_API int gmsh::model::occ::addEllipse(
  const double x, const double y, const double z, const double r1,
  const double r2, const int tag, const double angle1, const double angle2,
  const std::vector<double> &zAxis, const std::vector<double> &xAxis)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addEllipse(
    outTag, x, y, z, r1, r2, angle1, angle2, zAxis, xAxis);
  return outTag;
}

GMSH_API int gmsh::model::occ::addSpline(const std::vector<int> &pointTags,
                                         const int tag,
                                         const std::vector<double> &tangents)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  std::vector<SVector3> t;
  if(tangents.size() % 3) {
    Msg::Error("Number of entries in tangents should be a multiple of 3");
  }
  else if(!tangents.empty()) {
    for(std::size_t i = 0; i < tangents.size(); i += 3) {
      t.push_back(SVector3(tangents[i], tangents[i + 1], tangents[i + 2]));
    }
  }
  GModel::current()->getOCCInternals()->addSpline(outTag, pointTags, t);
  return outTag;
}

GMSH_API int gmsh::model::occ::addBSpline(
  const std::vector<int> &pointTags, const int tag, const int degree,
  const std::vector<double> &weights, const std::vector<double> &knots,
  const std::vector<int> &multiplicities)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addBSpline(
    outTag, pointTags, degree, weights, knots, multiplicities);
  return outTag;
}

GMSH_API int gmsh::model::occ::addBezier(const std::vector<int> &pointTags,
                                         const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addBezier(outTag, pointTags);
  return outTag;
}

GMSH_API int gmsh::model::occ::addWire(const std::vector<int> &curveTags,
                                       const int tag, const bool checkClosed)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addWire(outTag, curveTags, checkClosed);
  return outTag;
}

GMSH_API int gmsh::model::occ::addCurveLoop(const std::vector<int> &curveTags,
                                            const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addCurveLoop(outTag, curveTags);
  return outTag;
}

GMSH_API int gmsh::model::occ::addRectangle(const double x, const double y,
                                            const double z, const double dx,
                                            const double dy, const int tag,
                                            const double roundedRadius)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addRectangle(outTag, x, y, z, dx, dy,
                                                     roundedRadius);
  return outTag;
}

GMSH_API int gmsh::model::occ::addDisk(const double xc, const double yc,
                                       const double zc, const double rx,
                                       const double ry, const int tag,
                                       const std::vector<double> &zAxis,
                                       const std::vector<double> &xAxis)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addDisk(outTag, xc, yc, zc, rx, ry,
                                                zAxis, xAxis);
  return outTag;
}

GMSH_API int gmsh::model::occ::addPlaneSurface(const std::vector<int> &wireTags,
                                               const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addPlaneSurface(outTag, wireTags);
  return outTag;
}

GMSH_API int gmsh::model::occ::addSurfaceFilling(
  const int wireTag, const int tag, const std::vector<int> &pointTags,
  const int degree, const int numPointsOnCurves, const int numIter,
  const bool anisotropic, const double tol2d, const double tol3d,
  const double tolAng, const double tolCurv, const int maxDegree,
  const int maxSegments)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  std::vector<int> surf, surfCont;
  GModel::current()->getOCCInternals()->addSurfaceFilling(
    outTag, wireTag, pointTags, surf, surfCont, degree, numPointsOnCurves,
    numIter, anisotropic, tol2d, tol3d, tolAng, tolCurv, maxDegree,
    maxSegments);
  return outTag;
}

GMSH_API int gmsh::model::occ::addBSplineFilling(const int wireTag,
                                                 const int tag,
                                                 const std::string &type)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addBSplineFilling(outTag, wireTag,
                                                          type);
  return outTag;
}

GMSH_API int gmsh::model::occ::addBezierFilling(const int wireTag,
                                                const int tag,
                                                const std::string &type)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addBezierFilling(outTag, wireTag, type);
  return outTag;
}

GMSH_API int gmsh::model::occ::addBSplineSurface(
  const std::vector<int> &pointTags, const int numPointsU, const int tag,
  const int degreeU, const int degreeV, const std::vector<double> &weights,
  const std::vector<double> &knotsU, const std::vector<double> &knotsV,
  const std::vector<int> &multiplicitiesU,
  const std::vector<int> &multiplicitiesV, const std::vector<int> &wireTags,
  const bool wire3D)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addBSplineSurface(
    outTag, pointTags, numPointsU, degreeU, degreeV, weights, knotsU, knotsV,
    multiplicitiesU, multiplicitiesV, wireTags, wire3D);
  return outTag;
}

GMSH_API int gmsh::model::occ::addBezierSurface(
  const std::vector<int> &pointTags, const int numPointsU, const int tag,
  const std::vector<int> &wireTags, const bool wire3D)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addBezierSurface(
    outTag, pointTags, numPointsU, wireTags, wire3D);
  return outTag;
}

GMSH_API int
gmsh::model::occ::addTrimmedSurface(const int surfaceTag,
                                    const std::vector<int> &wireTags,
                                    const bool wire3D, const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addTrimmedSurface(outTag, surfaceTag,
                                                          wireTags, wire3D);
  return outTag;
}

GMSH_API int
gmsh::model::occ::addSurfaceLoop(const std::vector<int> &surfaceTags,
                                 const int tag, const bool sewing)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addSurfaceLoop(outTag, surfaceTags,
                                                       sewing);
  return outTag;
}

GMSH_API int gmsh::model::occ::addVolume(const std::vector<int> &shellTags,
                                         const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addVolume(outTag, shellTags);
  return outTag;
}

GMSH_API int gmsh::model::occ::addSphere(const double xc, const double yc,
                                         const double zc, const double radius,
                                         const int tag, const double angle1,
                                         const double angle2,
                                         const double angle3)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addSphere(outTag, xc, yc, zc, radius,
                                                  angle1, angle2, angle3);
  return outTag;
}

GMSH_API int gmsh::model::occ::addBox(const double x, const double y,
                                      const double z, const double dx,
                                      const double dy, const double dz,
                                      const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addBox(outTag, x, y, z, dx, dy, dz);
  return outTag;
}

GMSH_API int gmsh::model::occ::addCylinder(const double x, const double y,
                                           const double z, const double dx,
                                           const double dy, const double dz,
                                           const double r, const int tag,
                                           const double angle)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addCylinder(outTag, x, y, z, dx, dy, dz,
                                                    r, angle);
  return outTag;
}

GMSH_API int gmsh::model::occ::addCone(const double x, const double y,
                                       const double z, const double dx,
                                       const double dy, const double dz,
                                       const double r1, const double r2,
                                       const int tag, const double angle)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addCone(outTag, x, y, z, dx, dy, dz, r1,
                                                r2, angle);
  return outTag;
}

GMSH_API int gmsh::model::occ::addWedge(const double x, const double y,
                                        const double z, const double dx,
                                        const double dy, const double dz,
                                        const int tag, const double ltx,
                                        const std::vector<double> &zAxis)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addWedge(outTag, x, y, z, dx, dy, dz,
                                                 ltx, zAxis);
  return outTag;
}

GMSH_API int gmsh::model::occ::addTorus(const double x, const double y,
                                        const double z, const double r1,
                                        const double r2, const int tag,
                                        const double angle,
                                        const std::vector<double> &zAxis)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->addTorus(outTag, x, y, z, r1, r2, angle,
                                                 zAxis);
  return outTag;
}

GMSH_API void gmsh::model::occ::addThruSections(
  const std::vector<int> &wireTags, vectorpair &outDimTags, const int tag,
  const bool makeSolid, const bool makeRuled, const int maxDegree,
  const std::string &continuity, const std::string &parametrization,
  const bool smoothing)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->addThruSections(
    tag, wireTags, makeSolid, makeRuled, outDimTags, maxDegree, continuity,
    parametrization, smoothing);
}

GMSH_API void gmsh::model::occ::addThickSolid(
  const int volumeTag, const std::vector<int> &excludeSurfaceTags,
  const double offset, vectorpair &outDimTags, const int tag)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->addThickSolid(
    tag, volumeTag, excludeSurfaceTags, offset, outDimTags);
}

GMSH_API void gmsh::model::occ::extrude(const vectorpair &dimTags,
                                        const double dx, const double dy,
                                        const double dz, vectorpair &outDimTags,
                                        const std::vector<int> &numElements,
                                        const std::vector<double> &heights,
                                        const bool recombine)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  ExtrudeParams *e = _getExtrudeParams(numElements, heights, recombine);
  GModel::current()->getOCCInternals()->extrude(dimTags, dx, dy, dz, outDimTags,
                                                e);
  if(e) delete e;
}

GMSH_API void gmsh::model::occ::revolve(
  const vectorpair &dimTags, const double x, const double y, const double z,
  const double ax, const double ay, const double az, const double angle,
  vectorpair &outDimTags, const std::vector<int> &numElements,
  const std::vector<double> &heights, const bool recombine)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  ExtrudeParams *e = _getExtrudeParams(numElements, heights, recombine);
  GModel::current()->getOCCInternals()->revolve(dimTags, x, y, z, ax, ay, az,
                                                angle, outDimTags, e);
  if(e) delete e;
}

GMSH_API void gmsh::model::occ::addPipe(const vectorpair &dimTags,
                                        const int wireTag,
                                        vectorpair &outDimTags,
                                        const std::string &trihedron)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->addPipe(dimTags, wireTag, outDimTags,
                                                trihedron);
}

GMSH_API void gmsh::model::occ::fillet(const std::vector<int> &volumeTags,
                                       const std::vector<int> &curveTags,
                                       const std::vector<double> &radii,
                                       vectorpair &outDimTags,
                                       const bool removeVolume)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->fillet(volumeTags, curveTags, radii,
                                               outDimTags, removeVolume);
}

GMSH_API void gmsh::model::occ::chamfer(const std::vector<int> &volumeTags,
                                        const std::vector<int> &curveTags,
                                        const std::vector<int> &surfaceTags,
                                        const std::vector<double> &distances,
                                        vectorpair &outDimTags,
                                        const bool removeVolume)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->chamfer(
    volumeTags, curveTags, surfaceTags, distances, outDimTags, removeVolume);
}

GMSH_API void gmsh::model::occ::defeature(const std::vector<int> &volumeTags,
                                          const std::vector<int> &surfaceTags,
                                          vectorpair &outDimTags,
                                          const bool removeVolume)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->defeature(volumeTags, surfaceTags,
                                                  outDimTags, removeVolume);
}

GMSH_API int gmsh::model::occ::fillet2D(const int edgeTag1, const int edgeTag2,
                                        const double radius, const int tag,
                                        const int pointTag, const bool reverse)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->fillet2D(outTag, edgeTag1, edgeTag2,
                                                 radius, pointTag, reverse);
  return outTag;
}

GMSH_API int gmsh::model::occ::chamfer2D(const int edgeTag1, const int edgeTag2,
                                         const double distance1,
                                         const double distance2, const int tag)
{
  if(!_checkInit()) return -1;
  _createOcc();
  int outTag = tag;
  GModel::current()->getOCCInternals()->chamfer2D(outTag, edgeTag1, edgeTag2,
                                                  distance1, distance2);
  return outTag;
}

GMSH_API void gmsh::model::occ::offsetCurve(const int curveLoopTag,
                                            const double offset,
                                            vectorpair &outDimTags)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->offsetCurve(curveLoopTag, offset,
                                                    outDimTags);
}

GMSH_API void gmsh::model::occ::fuse(const vectorpair &objectDimTags,
                                     const vectorpair &toolDimTags,
                                     vectorpair &outDimTags,
                                     std::vector<vectorpair> &outDimTagsMap,
                                     const int tag, const bool removeObject,
                                     const bool removeTool)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  outDimTagsMap.clear();
  GModel::current()->getOCCInternals()->booleanUnion(
    tag, objectDimTags, toolDimTags, outDimTags, outDimTagsMap, removeObject,
    removeTool);
}

GMSH_API void gmsh::model::occ::getDistance(const int dim1, const int tag1,
                                            const int dim2, const int tag2,
                                            double &distance, double &x1,
                                            double &y1, double &z1, double &x2,
                                            double &y2, double &z2)
{
  if(!_checkInit()) return;
  _createOcc();
  bool ret = GModel::current()->getOCCInternals()->getDistance(
    dim1, tag1, dim2, tag2, distance, x1, y1, z1, x2, y2, z2);
  if(!ret) distance = -1.;
}

GMSH_API void gmsh::model::occ::getClosestEntities(
  const double x, const double y, const double z, const vectorpair &dimTags,
  vectorpair &outDimTags, std::vector<double> &distances,
  std::vector<double> &coord, const int n)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  distances.clear();
  coord.clear();
  GModel::current()->getOCCInternals()->getClosestEntities(
    x, y, z, dimTags, outDimTags, distances, coord, n);
}

GMSH_API void gmsh::model::occ::intersect(
  const vectorpair &objectDimTags, const vectorpair &toolDimTags,
  vectorpair &outDimTags, std::vector<vectorpair> &outDimTagsMap, const int tag,
  const bool removeObject, const bool removeTool)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  outDimTagsMap.clear();
  GModel::current()->getOCCInternals()->booleanIntersection(
    tag, objectDimTags, toolDimTags, outDimTags, outDimTagsMap, removeObject,
    removeTool);
}

GMSH_API void gmsh::model::occ::cut(const vectorpair &objectDimTags,
                                    const vectorpair &toolDimTags,
                                    vectorpair &outDimTags,
                                    std::vector<vectorpair> &outDimTagsMap,
                                    const int tag, const bool removeObject,
                                    const bool removeTool)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  outDimTagsMap.clear();
  GModel::current()->getOCCInternals()->booleanDifference(
    tag, objectDimTags, toolDimTags, outDimTags, outDimTagsMap, removeObject,
    removeTool);
}

GMSH_API void gmsh::model::occ::fragment(const vectorpair &objectDimTags,
                                         const vectorpair &toolDimTags,
                                         vectorpair &outDimTags,
                                         std::vector<vectorpair> &outDimTagsMap,
                                         const int tag, const bool removeObject,
                                         const bool removeTool)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  outDimTagsMap.clear();
  GModel::current()->getOCCInternals()->booleanFragments(
    tag, objectDimTags, toolDimTags, outDimTags, outDimTagsMap, removeObject,
    removeTool);
}

GMSH_API void gmsh::model::occ::translate(const vectorpair &dimTags,
                                          const double dx, const double dy,
                                          const double dz)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->translate(dimTags, dx, dy, dz);
}

GMSH_API void gmsh::model::occ::rotate(const vectorpair &dimTags,
                                       const double x, const double y,
                                       const double z, const double ax,
                                       const double ay, const double az,
                                       const double angle)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->rotate(dimTags, x, y, z, ax, ay, az,
                                               angle);
}

GMSH_API void gmsh::model::occ::dilate(const vectorpair &dimTags,
                                       const double x, const double y,
                                       const double z, const double a,
                                       const double b, const double c)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->dilate(dimTags, x, y, z, a, b, c);
}

GMSH_API void gmsh::model::occ::mirror(const vectorpair &dimTags,
                                       const double a, const double b,
                                       const double c, const double d)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->symmetry(dimTags, a, b, c, d);
}

// will be deprecated
GMSH_API void gmsh::model::occ::symmetrize(const vectorpair &dimTags,
                                           const double a, const double b,
                                           const double c, const double d)
{
  gmsh::model::occ::mirror(dimTags, a, b, c, d);
}

GMSH_API void
gmsh::model::occ::affineTransform(const vectorpair &dimTags,
                                  const std::vector<double> &affineTransform)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->affine(dimTags, affineTransform);
}

GMSH_API void gmsh::model::occ::copy(const vectorpair &dimTags,
                                     vectorpair &outDimTags)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->copy(dimTags, outDimTags);
}

GMSH_API void gmsh::model::occ::remove(const vectorpair &dimTags,
                                       const bool recursive)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->remove(dimTags, recursive);
}

GMSH_API void gmsh::model::occ::removeAllDuplicates()
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->removeAllDuplicates();
}

GMSH_API void gmsh::model::occ::healShapes(
  vectorpair &outDimTags, const vectorpair &inDimTags, const double tolerance,
  const bool fixDegenerated, const bool fixSmallEdges, const bool fixSmallFaces,
  const bool sewFaces, const bool makeSolids, const bool fixTolerances)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->healShapes(
    inDimTags, outDimTags, tolerance, fixDegenerated, fixSmallEdges,
    fixSmallFaces, sewFaces, makeSolids, fixTolerances);
}

GMSH_API void gmsh::model::occ::convertToNURBS(const vectorpair &inDimTags)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->convertToNURBS(inDimTags);
}

GMSH_API void gmsh::model::occ::importShapes(const std::string &fileName,
                                             vectorpair &outDimTags,
                                             const bool highestDimOnly,
                                             const std::string &format)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
  GModel::current()->getOCCInternals()->importShapes(fileName, highestDimOnly,
                                                     outDimTags, format);
}

GMSH_API void gmsh::model::occ::importShapesNativePointer(
  const void *shape, vectorpair &outDimTags, const bool highestDimOnly)
{
  if(!_checkInit()) return;
  _createOcc();
  outDimTags.clear();
#if defined(HAVE_OCC)
  GModel::current()->getOCCInternals()->importShapes(
    static_cast<const TopoDS_Shape *>(shape), highestDimOnly, outDimTags);
#else
  Msg::Error("Gmsh requires OpenCASCADE to import native shape");
#endif
}

GMSH_API void gmsh::model::occ::getEntities(vectorpair &dimTags, const int dim)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->getEntities(dimTags, dim);
}

GMSH_API void gmsh::model::occ::getEntitiesInBoundingBox(
  const double xmin, const double ymin, const double zmin, const double xmax,
  const double ymax, const double zmax, vectorpair &dimTags, const int dim)
{
  if(!_checkInit()) return;
  _createOcc();
  dimTags.clear();
  GModel::current()->getOCCInternals()->getEntitiesInBoundingBox(
    xmin, ymin, zmin, xmax, ymax, zmax, dimTags, dim);
}

GMSH_API void gmsh::model::occ::getBoundingBox(const int dim, const int tag,
                                               double &xmin, double &ymin,
                                               double &zmin, double &xmax,
                                               double &ymax, double &zmax)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->getBoundingBox(dim, tag, xmin, ymin,
                                                       zmin, xmax, ymax, zmax);
}

GMSH_API void
gmsh::model::occ::getCurveLoops(const int surfaceTag,
                                std::vector<int> &curveLooptags,
                                std::vector<std::vector<int>> &curveTags)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->getCurveLoops(surfaceTag, curveLooptags,
                                                      curveTags);
}

GMSH_API void
gmsh::model::occ::getSurfaceLoops(const int volumeTag,
                                  std::vector<int> &surfaceLoopTags,
                                  std::vector<std::vector<int>> &surfaceTags)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->getSurfaceLoops(
    volumeTag, surfaceLoopTags, surfaceTags);
}

GMSH_API void gmsh::model::occ::getMass(const int dim, const int tag,
                                        double &mass)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->getMass(dim, tag, mass);
}

GMSH_API void gmsh::model::occ::getCenterOfMass(const int dim, const int tag,
                                                double &x, double &y, double &z)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->getCenterOfMass(dim, tag, x, y, z);
}

GMSH_API void gmsh::model::occ::getMatrixOfInertia(const int dim, const int tag,
                                                   std::vector<double> &m)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->getMatrixOfInertia(dim, tag, m);
}

GMSH_API int gmsh::model::occ::getMaxTag(const int dim)
{
  if(!_checkInit()) return -1;
  _createOcc();
  return GModel::current()->getOCCInternals()->getMaxTag(dim);
}

GMSH_API void gmsh::model::occ::setMaxTag(const int dim, const int maxTag)
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->setMaxTag(dim, maxTag);
}

GMSH_API void gmsh::model::occ::synchronize()
{
  if(!_checkInit()) return;
  _createOcc();
  GModel::current()->getOCCInternals()->synchronize(GModel::current());
}

// gmsh::model::occ::mesh

GMSH_API void gmsh::model::occ::mesh::setSize(const vectorpair &dimTags,
                                              const double size)
{
  if(!_checkInit()) return;
  _createOcc();
  for(std::size_t i = 0; i < dimTags.size(); i++) {
    int dim = dimTags[i].first, tag = dimTags[i].second;
    GModel::current()->getOCCInternals()->setMeshSize(dim, tag, size);
  }
}

// gmsh::model::discrete

#if defined(HAVE_DISCRETECAD)
static DiscreteCAD_Internals *_discreteCAD()
{
  if(!GModel::current()->getDiscreteCADInternals())
    GModel::current()->createDiscreteCADInternals();
  return GModel::current()->getDiscreteCADInternals();
}
#endif

GMSH_API int gmsh::model::discrete::addBox(const double x, const double y,
                                           const double z, const double dx,
                                           const double dy, const double dz,
                                           const int tag)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_DISCRETECAD)
  int outTag = tag;
  if(!_discreteCAD()->addBox(outTag, x, y, z, dx, dy, dz)) return -1;
  return outTag;
#else
  Msg::Error("Discrete CAD modeler not available");
  return -1;
#endif
}

GMSH_API int gmsh::model::discrete::addSphere(const double xc,
                                              const double yc,
                                              const double zc,
                                              const double radius,
                                              const int tag,
                                              const double tolerance)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_DISCRETECAD)
  int outTag = tag;
  if(!_discreteCAD()->addSphere(outTag, xc, yc, zc, radius, tolerance))
    return -1;
  return outTag;
#else
  Msg::Error("Discrete CAD modeler not available");
  return -1;
#endif
}

GMSH_API int gmsh::model::discrete::addRectangle(const double x,
                                                 const double y,
                                                 const double z,
                                                 const double dx,
                                                 const double dy,
                                                 const int tag)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_DISCRETECAD)
  int outTag = tag;
  if(!_discreteCAD()->addRectangle(outTag, x, y, z, dx, dy)) return -1;
  return outTag;
#else
  Msg::Error("Discrete CAD modeler not available");
  return -1;
#endif
}

GMSH_API int gmsh::model::discrete::addDisk(
  const double xc, const double yc, const double zc, const double rx,
  const double ry, const int tag, const std::vector<double> &zAxis,
  const std::vector<double> &xAxis, const double tolerance)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_DISCRETECAD)
  int outTag = tag;
  if(!_discreteCAD()->addDisk(outTag, xc, yc, zc, rx, ry, zAxis, xAxis,
                              tolerance))
    return -1;
  return outTag;
#else
  Msg::Error("Discrete CAD modeler not available");
  return -1;
#endif
}

GMSH_API int gmsh::model::discrete::addCylinder(
  const double x, const double y, const double z, const double dx,
  const double dy, const double dz, const double r, const int tag,
  const double tolerance)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_DISCRETECAD)
  int outTag = tag;
  if(!_discreteCAD()->addCylinder(outTag, x, y, z, dx, dy, dz, r, tolerance))
    return -1;
  return outTag;
#else
  Msg::Error("Discrete CAD modeler not available");
  return -1;
#endif
}

GMSH_API int gmsh::model::discrete::addCone(
  const double x, const double y, const double z, const double dx,
  const double dy, const double dz, const double r1, const double r2,
  const int tag, const double tolerance)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_DISCRETECAD)
  int outTag = tag;
  if(!_discreteCAD()->addCone(outTag, x, y, z, dx, dy, dz, r1, r2,
                              tolerance))
    return -1;
  return outTag;
#else
  Msg::Error("Discrete CAD modeler not available");
  return -1;
#endif
}

GMSH_API int gmsh::model::discrete::addTorus(const double x, const double y,
                                             const double z, const double r1,
                                             const double r2, const int tag,
                                             const std::vector<double> &zAxis,
                                             const double tolerance)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_DISCRETECAD)
  int outTag = tag;
  if(!_discreteCAD()->addTorus(outTag, x, y, z, r1, r2, zAxis, tolerance))
    return -1;
  return outTag;
#else
  Msg::Error("Discrete CAD modeler not available");
  return -1;
#endif
}

static void _discreteBoolean(int op, const gmsh::vectorpair &objectDimTags,
                             const gmsh::vectorpair &toolDimTags,
                             gmsh::vectorpair &outDimTags,
                             std::vector<gmsh::vectorpair> &outDimTagsMap,
                             const int tag, const bool removeObject,
                             const bool removeTool)
{
  outDimTags.clear();
  outDimTagsMap.clear();
#if defined(HAVE_DISCRETECAD)
  _discreteCAD()->booleanOperation(op, objectDimTags, toolDimTags, outDimTags,
                                   outDimTagsMap, tag, removeObject,
                                   removeTool);
#else
  Msg::Error("Discrete CAD modeler not available");
#endif
}

GMSH_API void gmsh::model::discrete::fuse(
  const vectorpair &objectDimTags, const vectorpair &toolDimTags,
  vectorpair &outDimTags, std::vector<vectorpair> &outDimTagsMap,
  const int tag, const bool removeObject, const bool removeTool)
{
  if(!_checkInit()) return;
  _discreteBoolean(0, objectDimTags, toolDimTags, outDimTags, outDimTagsMap,
                   tag, removeObject, removeTool);
}

GMSH_API void gmsh::model::discrete::intersect(
  const vectorpair &objectDimTags, const vectorpair &toolDimTags,
  vectorpair &outDimTags, std::vector<vectorpair> &outDimTagsMap,
  const int tag, const bool removeObject, const bool removeTool)
{
  if(!_checkInit()) return;
  _discreteBoolean(1, objectDimTags, toolDimTags, outDimTags, outDimTagsMap,
                   tag, removeObject, removeTool);
}

GMSH_API void gmsh::model::discrete::cut(
  const vectorpair &objectDimTags, const vectorpair &toolDimTags,
  vectorpair &outDimTags, std::vector<vectorpair> &outDimTagsMap,
  const int tag, const bool removeObject, const bool removeTool)
{
  if(!_checkInit()) return;
  _discreteBoolean(2, objectDimTags, toolDimTags, outDimTags, outDimTagsMap,
                   tag, removeObject, removeTool);
}

GMSH_API void gmsh::model::discrete::fillet(const std::vector<int> &volumeTags,
                                            const std::vector<int> &curveTags,
                                            const std::vector<double> &radii,
                                            vectorpair &outDimTags,
                                            const bool removeVolume)
{
  if(!_checkInit()) return;
  outDimTags.clear();
#if defined(HAVE_DISCRETECAD)
  _discreteCAD()->fillet(volumeTags, curveTags, radii, outDimTags,
                         removeVolume);
#else
  Msg::Error("Discrete CAD modeler not available");
#endif
}

GMSH_API void gmsh::model::discrete::importShapes(
  const std::string &fileName, const double angle, vectorpair &outDimTags,
  const double curveAngle, const double tolerance)
{
  if(!_checkInit()) return;
  outDimTags.clear();
#if defined(HAVE_DISCRETECAD)
  _discreteCAD()->importShapes(fileName, angle, curveAngle, tolerance,
                               outDimTags);
#else
  Msg::Error("Discrete CAD modeler not available");
#endif
}

GMSH_API void gmsh::model::discrete::addTriangulation(
  const std::vector<double> &coord, const std::vector<std::size_t> &triangles,
  const double angle, vectorpair &outDimTags, const double curveAngle,
  const double tolerance)
{
  if(!_checkInit()) return;
  outDimTags.clear();
#if defined(HAVE_DISCRETECAD)
  _discreteCAD()->addTriangulation(coord, triangles, std::vector<int>(),
                                   angle, curveAngle, tolerance, outDimTags);
#else
  Msg::Error("Discrete CAD modeler not available");
#endif
}

GMSH_API void gmsh::model::discrete::remove(const vectorpair &dimTags,
                                            const bool recursive)
{
  if(!_checkInit()) return;
#if defined(HAVE_DISCRETECAD)
  _discreteCAD()->remove(dimTags, recursive);
#else
  Msg::Error("Discrete CAD modeler not available");
#endif
}

GMSH_API void gmsh::model::discrete::synchronize()
{
  if(!_checkInit()) return;
#if defined(HAVE_DISCRETECAD)
  if(_discreteCAD()->getChanged())
    _discreteCAD()->synchronize(GModel::current());
#else
  Msg::Error("Discrete CAD modeler not available");
#endif
}

// gmsh::view

GMSH_API int gmsh::view::add(const std::string &name, const int tag)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_POST)
  PView *view = new PView(tag);
  view->getData()->setName(name);
#if defined(HAVE_FLTK)
  if(FlGui::available()) FlGui::instance()->updateViews(true);
#endif
  return view->getTag();
#else
  Msg::Error("Views require the post-processing module");
  return -1;
#endif
}

GMSH_API void gmsh::view::remove(const int tag)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  delete view;
#if defined(HAVE_FLTK)
  if(FlGui::available()) FlGui::instance()->updateViews(true);
#endif
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API int gmsh::view::getIndex(const int tag)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return -1;
  }
  return view->getIndex();
#else
  Msg::Error("Views require the post-processing module");
  return -1;
#endif
}

GMSH_API void gmsh::view::getTags(std::vector<int> &tags)
{
  if(!_checkInit()) return;
  tags.clear();
#if defined(HAVE_POST)
  for(std::size_t i = 0; i < PView::list.size(); i++)
    tags.push_back(PView::list[i]->getTag());
#else
  Msg::Error("Views require the post-processing module");
#endif
}

template <class T>
static void
_addModelData(const int tag, const int step, const std::string &modelName,
              const std::string &dataType, const std::vector<std::size_t> &tags,
              const T &data, const double time, const int numComponents,
              const int partition)
{
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  GModel *model = GModel::current();
  if(modelName.size()) {
    model = GModel::findByName(modelName);
    if(!model) {
      Msg::Error("Unknown model '%s'", modelName.c_str());
      return;
    }
  }
  PViewDataGModel::DataType type;
  if(dataType == "NodeData")
    type = PViewDataGModel::NodeData;
  else if(dataType == "ElementData")
    type = PViewDataGModel::ElementData;
  else if(dataType == "ElementNodeData")
    type = PViewDataGModel::ElementNodeData;
  else if(dataType == "GaussPointData")
    type = PViewDataGModel::GaussPointData;
  else if(dataType == "Beam")
    type = PViewDataGModel::BeamData;
  else {
    Msg::Error("Unknown type of view to add '%s'", dataType.c_str());
    return;
  }

  PViewDataGModel *d = dynamic_cast<PViewDataGModel *>(view->getData());
  bool changeType = false;
  if(d && d->getType() != type) {
    Msg::Warning("Changing type of view to '%s'", dataType.c_str());
    changeType = true;
  }
  if(!d || changeType) { // change view type
    std::string name = view->getData()->getName();
    delete view->getData();
    d = new PViewDataGModel(type);
    d->setName(name);
    d->setFileName(name + ".msh");
    view->setData(d);
  }
  if(!d->addData(model, tags, data, step, time, partition, numComponents)) {
    Msg::Error("Could not add model data");
    return;
  }
  view->setChanged(true);
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::addModelData(
  const int tag, const int step, const std::string &modelName,
  const std::string &dataType, const std::vector<std::size_t> &tags,
  const std::vector<std::vector<double>> &data, const double time,
  const int numComponents, const int partition)
{
  if(!_checkInit()) return;
  if(tags.size() != data.size()) {
    Msg::Error("Incompatible number of tags and data");
    return;
  }
  _addModelData(tag, step, modelName, dataType, tags, data, time, numComponents,
                partition);
}

GMSH_API void gmsh::view::addHomogeneousModelData(
  const int tag, const int step, const std::string &modelName,
  const std::string &dataType, const std::vector<std::size_t> &tags,
  const std::vector<double> &data, const double time, const int numComponents,
  const int partition)
{
  if(!_checkInit()) return;
  _addModelData(tag, step, modelName, dataType, tags, data, time, numComponents,
                partition);
}

#if defined(HAVE_POST)
static stepData<double> *_getModelData(const int tag, const int step,
                                       std::string &dataType, double &time,
                                       int &numComponents, int &numEnt,
                                       int &maxMult)
{
  if(!_checkInit()) return nullptr;
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return nullptr;
  }
  PViewDataGModel *d = dynamic_cast<PViewDataGModel *>(view->getData());
  if(!d) {
    Msg::Error("View with tag %d does not contain model data", tag);
    return nullptr;
  }
  if(d->getType() == PViewDataGModel::NodeData)
    dataType = "NodeData";
  else if(d->getType() == PViewDataGModel::ElementData)
    dataType = "ElementData";
  else if(d->getType() == PViewDataGModel::ElementNodeData)
    dataType = "ElementNodeData";
  else if(d->getType() == PViewDataGModel::GaussPointData)
    dataType = "GaussPointData";
  else if(d->getType() == PViewDataGModel::BeamData)
    dataType = "Beam";
  else
    dataType = "Unknown";
  stepData<double> *s = d->getStepData(step);
  if(!s) {
    Msg::Error("View with tag %d does not contain model data for step %d", tag,
               step);
    return nullptr;
  }
  time = s->getTime();
  numComponents = s->getNumComponents();
  numEnt = 0;
  maxMult = 0;
  for(std::size_t i = 0; i < s->getNumData(); i++) {
    if(s->getData(i)) {
      numEnt++;
      maxMult = std::max(maxMult, s->getMult(i));
    }
  }
  return s;
}
#endif

GMSH_API void gmsh::view::getModelData(const int tag, const int step,
                                       std::string &dataType,
                                       std::vector<std::size_t> &tags,
                                       std::vector<std::vector<double>> &data,
                                       double &time, int &numComponents)
{
  if(!_checkInit()) return;
  tags.clear();
  data.clear();
  dataType.clear();
  time = 0.;
  numComponents = 0;
#if defined(HAVE_POST)
  int numEnt, maxMult;
  stepData<double> *s =
    _getModelData(tag, step, dataType, time, numComponents, numEnt, maxMult);
  if(!s || !numComponents || !numEnt || !maxMult) return;
  data.resize(numEnt);
  tags.resize(numEnt);
  std::size_t j = 0;
  for(std::size_t i = 0; i < s->getNumData(); i++) {
    double *dd = s->getData(i);
    if(dd) {
      tags[j] = i;
      int mult = s->getMult(i);
      data[j].resize(numComponents * mult);
      for(int k = 0; k < numComponents * mult; k++) data[j][k] = dd[k];
      j++;
    }
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::getHomogeneousModelData(
  const int tag, const int step, std::string &dataType,
  std::vector<std::size_t> &tags, std::vector<double> &data, double &time,
  int &numComponents)
{
  if(!_checkInit()) return;
  tags.clear();
  data.clear();
  dataType.clear();
  time = 0.;
  numComponents = 0;
#if defined(HAVE_POST)
  int numEnt, maxMult;
  stepData<double> *s =
    _getModelData(tag, step, dataType, time, numComponents, numEnt, maxMult);
  if(!s || !numComponents || !numEnt || !maxMult) return;
  data.resize(numEnt * numComponents * maxMult, 0.);
  tags.resize(numEnt);
  std::size_t j = 0;
  for(std::size_t i = 0; i < s->getNumData(); i++) {
    double *dd = s->getData(i);
    if(dd) {
      tags[j] = i;
      int mult = s->getMult(i);
      for(int k = 0; k < numComponents * mult; k++) {
        data[j * numComponents * maxMult + k] = dd[k];
      }
      j++;
    }
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

// for better performance, manual C implementation of gmsh::view::getModelData;
// like the generated wrappers in api/gmshc.cpp, it must not let an exception
// (thrown by Msg::Error when General.AbortOnError is 2) cross the C boundary
GMSH_API void gmshViewGetModelData(const int tag, const int step,
                                   char **dataType, size_t **tags,
                                   size_t *tags_n, double ***data,
                                   size_t **data_n, size_t *data_nn,
                                   double *time, int *numComponents, int *ierr)
{
  if(ierr) *ierr = 0;
  try {
    if(!_checkInit()) {
      if(ierr) *ierr = -1;
      return;
    }
#if defined(HAVE_POST)
    PView *view = PView::getViewByTag(tag);
    if(!view) {
      if(ierr) *ierr = 2;
      Msg::Error("Unknown view with tag %d", tag);
      return;
    }
    PViewDataGModel *d = dynamic_cast<PViewDataGModel *>(view->getData());
    if(!d) {
      if(ierr) *ierr = 2;
      Msg::Error("View with tag %d does not contain model data", tag);
      return;
    }
    stepData<double> *s = d->getStepData(step);
    if(!s) {
      if(ierr) *ierr = 2;
      Msg::Error("View with tag %d does not contain model data for step %d",
                 tag, step);
      return;
    }
    if(d->getType() == PViewDataGModel::NodeData)
      *dataType = strdup("NodeData");
    else if(d->getType() == PViewDataGModel::ElementData)
      *dataType = strdup("ElementData");
    else if(d->getType() == PViewDataGModel::ElementNodeData)
      *dataType = strdup("ElementNodeData");
    else if(d->getType() == PViewDataGModel::GaussPointData)
      *dataType = strdup("GaussPointData");
    else if(d->getType() == PViewDataGModel::BeamData)
      *dataType = strdup("Beam");
    else
      *dataType = strdup("Unknown");
    *tags_n = 0;
    *data_nn = 0;
    *time = s->getTime();
    *numComponents = s->getNumComponents();
    int numEnt = 0;
    for(size_t i = 0; i < s->getNumData(); i++) {
      if(s->getData(i)) numEnt++;
    }
    if(!numEnt) return;
    *tags_n = numEnt;
    *tags = (size_t *)Malloc(numEnt * sizeof(size_t));
    *data_nn = numEnt;
    *data_n = (size_t *)Malloc(numEnt * sizeof(size_t *));
    *data = (double **)Malloc(numEnt * sizeof(double *));
    size_t j = 0;
    for(size_t i = 0; i < s->getNumData(); i++) {
      double *dd = s->getData(i);
      if(dd) {
        (*tags)[j] = i;
        int mult = s->getMult(i);
        (*data_n)[j] = *numComponents * mult;
        (*data)[j] = (double *)Malloc(*numComponents * mult * sizeof(double));
        for(int k = 0; k < *numComponents * mult; k++) (*data)[j][k] = dd[k];
        j++;
      }
    }
#else
    if(ierr) *ierr = -1;
    Msg::Error("Views require the post-processing module");
#endif
  }
  catch(...) {
    if(ierr && !*ierr) *ierr = 1;
  }
}

GMSH_API void gmsh::view::addListData(const int tag,
                                      const std::string &dataType,
                                      const int numElements,
                                      const std::vector<double> &data)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  PViewDataList *d = dynamic_cast<PViewDataList *>(view->getData());
  if(!d) { // change the view type
    std::string name = view->getData()->getName();
    delete view->getData();
    d = new PViewDataList();
    d->setName(name);
    d->setFileName(name + ".pos");
    view->setData(d);
  }
  for(int idxtype = 0; idxtype < 24; idxtype++) {
    if(dataType == PViewDataList::listKinds[idxtype].name) {
      d->importList(idxtype, numElements, data, true);
      view->setChanged(true);
      return;
    }
  }
  Msg::Error("Unknown data type for list import");
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::getListData(const int tag,
                                      std::vector<std::string> &dataTypes,
                                      std::vector<int> &numElements,
                                      std::vector<std::vector<double>> &data,
                                      const bool returnAdaptive)
{
  if(!_checkInit()) return;
  dataTypes.clear();
  numElements.clear();
  data.clear();
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  if(returnAdaptive) view->adapt(true);
  PViewDataList *d =
    dynamic_cast<PViewDataList *>(view->getData(returnAdaptive));
  if(!d) {
    Msg::Error("View with tag %d does not contain list data", tag);
    return;
  }
  std::vector<int> N(24);
  std::vector<std::vector<double> *> V(24);
  d->getListPointers(&N[0], &V[0]);
  for(int idxtype = 0; idxtype < 24; idxtype++) {
    if(N[idxtype]) {
      dataTypes.push_back(PViewDataList::listKinds[idxtype].name);
      numElements.push_back(N[idxtype]);
      data.push_back(*V[idxtype]);
    }
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

#if defined(HAVE_POST)
static double getStringStyle(const std::vector<std::string> &style)
{
  if(style.empty()) return 0.;
  int align = 0, font = 0, fontsize = CTX::instance()->glFontSize;
  if(style.size() % 2) {
    Msg::Error("Number of string style attributes should be even");
  }
  else {
    for(std::size_t i = 0; i < style.size(); i += 2) {
      std::string key = style[i], val = style[i + 1];
#if defined(HAVE_OPENGL)
      if(key == "Font")
        font = drawContext::global()->getFontIndex(val.c_str());
      else if(key == "FontSize")
        fontsize = atoi(val.c_str());
      else if(key == "Align")
        align = drawContext::global()->getFontAlign(val.c_str());
#endif
    }
  }
  return (double)((align << 16) | (font << 8) | (fontsize));
}
#endif

GMSH_API void
gmsh::view::addListDataString(const int tag, const std::vector<double> &coord,
                              const std::vector<std::string> &data,
                              const std::vector<std::string> &style)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  PViewDataList *d = dynamic_cast<PViewDataList *>(view->getData());
  if(!d) { // change the view type
    std::string name = view->getData()->getName();
    delete view->getData();
    d = new PViewDataList();
    d->setName(name);
    d->setFileName(name + ".pos");
    view->setData(d);
  }
  if(coord.size() == 3)
    d->addString3D(coord[0], coord[1], coord[2], getStringStyle(style), data);
  else if(coord.size() == 2)
    d->addString2D(coord[0], coord[1], getStringStyle(style), data);
  d->finalize();
  view->setChanged(true);
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::getListDataStrings(const int tag, const int dim,
                                             std::vector<double> &coord,
                                             std::vector<std::string> &data,
                                             std::vector<std::string> &style)
{
  if(!_checkInit()) return;
  coord.clear();
  data.clear();
  style.clear();
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  PViewDataList *d = dynamic_cast<PViewDataList *>(view->getData());
  if(!d) {
    Msg::Error("View with tag %d does not contain list data", tag);
    return;
  }
  int nstep = d->getNumTimeSteps();
  if(dim == 3) {
    int ns = d->getNumStrings3D();
    for(int i = 0; i < ns; i++) {
      for(int j = 0; j < nstep; j++) {
        double x, y, z, styl;
        std::string s;
        d->getString3D(i, j, s, x, y, z, styl);
        if(i == 0) {
          coord.push_back(x);
          coord.push_back(y);
          coord.push_back(z);
        }
        data.push_back(s);
        // TODO convert style to strings, pad with empty strings so that all
        // strings return the same number of styling pairs
        style.push_back("");
      }
    }
  }
  else if(dim == 2) {
    int ns = d->getNumStrings2D();
    for(int i = 0; i < ns; i++) {
      for(int j = 0; j < nstep; j++) {
        double x, y, styl;
        std::string s;
        d->getString2D(i, j, s, x, y, styl);
        if(i == 0) {
          coord.push_back(x);
          coord.push_back(y);
        }
        data.push_back(s);
        // TODO convert style to strings, pad with empty strings so that all
        // strings return the same number of styling pairs
        style.push_back("");
      }
    }
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::setInterpolationMatrices(
  const int tag, const std::string &type, const int d,
  const std::vector<double> &coef, const std::vector<double> &exp,
  const int dGeo, const std::vector<double> &coefGeo,
  const std::vector<double> &expGeo)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  PViewData *data = view->getData();
  if(!data) {
    Msg::Error("View with tag %d does not contain any data", tag);
    return;
  }

  int itype = 0;
  if(type == "Line" || type == "line")
    itype = TYPE_LIN;
  else if(type == "Triangle" || type == "triangle")
    itype = TYPE_TRI;
  else if(type == "Quadrangle" || type == "quadrangle")
    itype = TYPE_QUA;
  else if(type == "Tetrahedron" || type == "tetrahedron")
    itype = TYPE_TET;
  else if(type == "Pyramid" || type == "pyramid")
    itype = TYPE_PYR;
  else if(type == "Prism" || type == "prism")
    itype = TYPE_PRI;
  else if(type == "Hexahedron" || type == "hexahedron")
    itype = TYPE_HEX;
  else {
    Msg::Error("Unknown element family type '%s'", type.c_str());
    return;
  }

  if(data->haveInterpolationMatrices(itype))
    data->deleteInterpolationMatrices(itype);

  if(d <= 0) return;

  // field interpolation coefficients and exponents
  if((int)coef.size() != d * d) {
    Msg::Error("Wrong number of coefficients (%d != %d x %d)", (int)coef.size(),
               d, d);
    return;
  }
  if((int)exp.size() != d * 3) {
    Msg::Error("Wrong number of exponents (%d != %d x 3)", (int)exp.size(), d);
    return;
  }
  fullMatrix<double> F(d, d), P(d, 3);
  for(int i = 0; i < d; i++) {
    for(int j = 0; j < d; j++) { F(i, j) = coef[d * i + j]; }
    for(int j = 0; j < 3; j++) { P(i, j) = exp[3 * i + j]; }
  }

  if(dGeo <= 0) {
    data->setInterpolationMatrices(itype, F, P);
    view->setChanged(true);
    return;
  }

  // geometry interpolation coefficients and exponents
  if((int)coefGeo.size() != dGeo * dGeo) {
    Msg::Error("Wrong number of coefficients (%d != %d x %d)",
               (int)coefGeo.size(), dGeo, dGeo);
    return;
  }
  if((int)expGeo.size() != dGeo * 3) {
    Msg::Error("Wrong number of exponents (%d != %d x 3)", (int)expGeo.size(),
               dGeo);
    return;
  }
  fullMatrix<double> Fg(dGeo, dGeo), Pg(dGeo, 3);
  for(int i = 0; i < dGeo; i++) {
    for(int j = 0; j < dGeo; j++) { Fg(i, j) = coefGeo[dGeo * i + j]; }
    for(int j = 0; j < 3; j++) { Pg(i, j) = expGeo[3 * i + j]; }
  }
  data->setInterpolationMatrices(itype, F, P, Fg, Pg);
  view->setChanged(true);
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API int gmsh::view::addAlias(const int refTag, const bool copyOptions,
                                  const int tag)
{
  if(!_checkInit()) return -1;
#if defined(HAVE_POST)
  PView *ref = PView::getViewByTag(refTag);
  if(!ref) {
    Msg::Error("Unknown view with tag %d", refTag);
    return -1;
  }
  PView *view = new PView(ref, copyOptions, tag);
#if defined(HAVE_FLTK)
  if(FlGui::available()) FlGui::instance()->updateViews(true);
#endif
  return view->getTag();
#else
  Msg::Error("Views require the post-processing module");
  return -1;
#endif
}

GMSH_API void gmsh::view::combine(const std::string &what,
                                  const std::string &how, const bool remove,
                                  const bool copyOptions)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  bool time = (what == "steps") ? true : false; // "elements"
  int ihow = (how == "all") ? 1 : (how == "name") ? 2 : 0; // "visible"
  PView::combine(time, ihow, remove, copyOptions);
#if defined(HAVE_FLTK)
  if(FlGui::available()) FlGui::instance()->updateViews(true);
#endif
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::probe(
  const int tag, const double x, const double y, const double z,
  std::vector<double> &values, double &distance, const int step,
  const int numComp, const bool gradient, const double distanceMax,
  const std::vector<double> &xElemCoord, const std::vector<double> &yElemCoord,
  const std::vector<double> &zElemCoord, const int dim)
{
  if(!_checkInit()) return;
  values.clear();
  distance = -1.;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  PViewData *data = view->getData();
  if(!data) {
    Msg::Error("No data in view %d", tag);
    return;
  }
  values.clear();
  std::vector<double> val(9 * data->getNumTimeSteps() * 3);
  int qn = 0;
  double *qx = nullptr, *qy = nullptr, *qz = nullptr;
  if(xElemCoord.size() && yElemCoord.size() && zElemCoord.size() &&
     xElemCoord.size() == yElemCoord.size() &&
     xElemCoord.size() == zElemCoord.size()) {
    qn = xElemCoord.size();
    qx = (double *)&xElemCoord[0];
    qy = (double *)&yElemCoord[0];
    qz = (double *)&zElemCoord[0];
  }
  int numSteps = (step < 0) ? data->getNumTimeSteps() : 1;
  int mult = gradient ? 3 : 1;
  int numVal = 0;
  distance = distanceMax;
  switch(numComp) {
  case 1:
    if(data->searchScalarClosest(x, y, z, distance, &val[0], step, nullptr, qn,
                                 qx, qy, qz, gradient, dim)) {
      numVal = numSteps * mult * 1;
    }
    break;
  case 3:
    if(data->searchVectorClosest(x, y, z, distance, &val[0], step, nullptr, qn,
                                 qx, qy, qz, gradient, dim)) {
      numVal = numSteps * mult * 3;
    }
    break;
  case 9:
    if(data->searchTensorClosest(x, y, z, distance, &val[0], step, nullptr, qn,
                                 qx, qy, qz, gradient, dim)) {
      numVal = numSteps * mult * 9;
    }
    break;
  default:
    if(data->searchScalarClosest(x, y, z, distance, &val[0], step, nullptr, qn,
                                 qx, qy, qz, gradient, dim)) {
      numVal = numSteps * mult * 1;
    }
    else if(data->searchVectorClosest(x, y, z, distance, &val[0], step, nullptr,
                                      qn, qx, qy, qz, gradient, dim)) {
      numVal = numSteps * mult * 3;
    }
    else if(data->searchTensorClosest(x, y, z, distance, &val[0], step, nullptr,
                                      qn, qx, qy, qz, gradient, dim)) {
      numVal = numSteps * mult * 9;
    }
    break;
  }
  for(int i = 0; i < numVal; i++) values.push_back(val[i]);
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::write(const int tag, const std::string &fileName,
                                const bool append)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  view->write(fileName, PView::AUTO, append);
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::setVisibilityPerWindow(const int tag, const int value,
                                                 const int windowIndex)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
#if defined(HAVE_FLTK)
  // (the windows are those of the GUI: none without it)
  if(!FlGui::available()) return;
  FlGui::instance()->setCurrentOpenglWindow(windowIndex);
  drawContext *ctx = FlGui::instance()->getCurrentDrawContext();
  if(value)
    ctx->show(view);
  else
    ctx->hide(view);
#endif
#else
  Msg::Error("Views require the post-processing module");
#endif
}

// gmsh::view::option

GMSH_API void gmsh::view::option::setNumber(int tag, const std::string &name,
                                            const double value)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(view) {
    if(!GmshSetOption("View", name, value, view->getIndex()))
      Msg::Error("Could not set option '%s' in view with tag %d", name.c_str(),
                 tag);
  }
  else {
    Msg::Error("Unknown view with tag %d", tag);
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::option::getNumber(int tag, const std::string &name,
                                            double &value)
{
  if(!_checkInit()) return;
  value = 0.;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(view) {
    if(!GmshGetOption("View", name, value, view->getIndex()))
      Msg::Error("Could not get option '%s' in view with tag %d", name.c_str(),
                 tag);
  }
  else {
    Msg::Error("Unknown view with tag %d", tag);
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::option::setString(int tag, const std::string &name,
                                            const std::string &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(view) {
    if(!GmshSetOption("View", name, value, view->getIndex()))
      Msg::Error("Could not set option '%s' in view with tag %d", name.c_str(),
                 tag);
  }
  else {
    Msg::Error("Unknown view with tag %d", tag);
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::option::getString(int tag, const std::string &name,
                                            std::string &value)
{
  if(!_checkInit()) return;
  value.clear();
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(view) {
    if(!GmshGetOption("View", name, value, view->getIndex()))
      Msg::Error("Could not get option '%s' in view with tag %d", name.c_str(),
                 tag);
  }
  else {
    Msg::Error("Unknown view with tag %d", tag);
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::option::setColor(int tag, const std::string &name,
                                           const int r, const int g,
                                           const int b, const int a)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(view) {
    unsigned int value = CTX::instance()->packColor(r, g, b, a);
    if(!GmshSetOption("View", name, value, view->getIndex()))
      Msg::Error("Could not set option '%s' in view with tag %d", name.c_str(),
                 tag);
  }
  else {
    Msg::Error("Unknown view with tag %d", tag);
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::option::getColor(int tag, const std::string &name,
                                           int &r, int &g, int &b, int &a)
{
  if(!_checkInit()) return;
  r = g = b = a = 0;
#if defined(HAVE_POST)
  PView *view = PView::getViewByTag(tag);
  if(view) {
    unsigned int value;
    if(GmshGetOption("View", name, value, view->getIndex())) {
      r = CTX::instance()->unpackRed(value);
      g = CTX::instance()->unpackGreen(value);
      b = CTX::instance()->unpackBlue(value);
      a = CTX::instance()->unpackAlpha(value);
    }
    else {
      Msg::Error("Could not get option '%s' in view with tag %d", name.c_str(),
                 tag);
    }
  }
  else {
    Msg::Error("Unknown view with tag %d", tag);
  }
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void gmsh::view::option::copy(const int refTag, const int tag)
{
  if(!_checkInit()) return;
#if defined(HAVE_POST)
  PView *ref = PView::getViewByTag(refTag);
  if(!ref) {
    Msg::Error("Unknown view with tag %d", refTag);
    return;
  }
  PView *view = PView::getViewByTag(tag);
  if(!view) {
    Msg::Error("Unknown view with tag %d", tag);
    return;
  }
  view->setOptions(ref->getOptions());
  view->setChanged(true);
#if defined(HAVE_FLTK)
  if(FlGui::available()) FlGui::instance()->updateViews(true);
#endif
#else
  Msg::Error("Views require the post-processing module");
#endif
}

GMSH_API void
gmsh::algorithm::triangulate(const std::vector<double> &coord,
                             std::vector<std::size_t> &tri,
                             const std::vector<std::size_t> &edges)

{
  if(!_checkInit()) return;
  tri.clear();
  if(coord.size() % 2) {
    Msg::Error("Number of 2D coordinates should be even");
    return;
  }
  if(edges.size() % 2) {
    Msg::Error("Number of edges index should be even");
    return;
  }
  for(std::size_t e : edges) {
    if(e < 1 || e > coord.size() / 2) {
      Msg::Error("Unknown point %lu in edges to recover", e);
      return;
    }
  }
#if defined(HAVE_MESH)
  SBoundingBox3d bbox;
  for(std::size_t i = 0; i < coord.size(); i += 2)
    bbox += SPoint3(coord[i], coord[i + 1], 0.);
  double lc = 10. * norm(SVector3(bbox.max(), bbox.min()));
  std::vector<MVertex *> verts(coord.size() / 2);
  std::size_t j = 0;
  for(std::size_t i = 0; i < coord.size(); i += 2) {
    double XX = 1.e-12 * lc * (double)rand() / (double)RAND_MAX;
    double YY = 1.e-12 * lc * (double)rand() / (double)RAND_MAX;
    MVertex *v = new MVertex(coord[i] + XX, coord[i + 1] + YY, 0.);
    v->setIndex(j);
    verts[j++] = v;
  }

  std::vector<MTriangle *> tris;
  if(edges.empty()) { delaunayMeshIn2D(verts, tris); }
  else {
    std::vector<MEdge> edgesToRecover(edges.size() / 2);
    for(std::size_t i = 0; i < edges.size(); i += 2)
      edgesToRecover[i / 2] =
        MEdge(verts[edges[i] - 1], verts[edges[i + 1] - 1]);
    delaunayMeshIn2D(verts, tris, true, &edgesToRecover);
  }

  tri.resize(3 * tris.size());
  for(std::size_t i = 0; i < tris.size(); i++) {
    MTriangle *t = tris[i];
    // counterclockwise in the (u, v) plane
    SPoint3 p0 = t->getVertex(0)->point(), p1 = t->getVertex(1)->point(),
            p2 = t->getVertex(2)->point();
    if(robustPredicates::orient2d(p0.data(), p1.data(), p2.data()) < 0)
      t->reverse();
    for(std::size_t j = 0; j < 3; j++)
      tri[3 * i + j] = t->getVertex(j)->getIndex() + 1; // start at 1
  }
  for(std::size_t i = 0; i < verts.size(); i++) delete verts[i];
  for(std::size_t i = 0; i < tris.size(); i++) delete tris[i];
#else
  Msg::Error("Triangulate requires the mesh module");
#endif
}

GMSH_API void gmsh::algorithm::tetrahedralize(
  const std::vector<double> &coord, std::vector<std::size_t> &tetra,
  std::vector<double> &steiner, const std::vector<std::size_t> &triangles)
{
  if(!_checkInit()) return;
  tetra.clear();
  steiner.clear();
  if(coord.size() % 3) {
    Msg::Error("Number of coordinates should be a multiple of 3");
    return;
  }
  if(triangles.size() % 3) {
    Msg::Error("Number of triangle points should be a multiple of 3");
    return;
  }
#if defined(HAVE_MESH)
  std::vector<MVertex *> verts(coord.size() / 3);
  std::size_t j = 0;
  for(std::size_t i = 0; i < coord.size(); i += 3) {
    MVertex *v = new MVertex(coord[i], coord[i + 1], coord[i + 2]);
    v->setIndex(j);
    verts[j++] = v;
  }
  for(std::size_t i = 0; i < triangles.size(); i++) {
    if(triangles[i] < 1 || triangles[i] > verts.size()) {
      Msg::Error("Unknown point %zu in triangle %zu", triangles[i], i / 3 + 1);
      for(std::size_t k = 0; k < verts.size(); k++) delete verts[k];
      return;
    }
  }
  std::vector<MTriangle> trianglesToRecover;
  for(std::size_t i = 0; i < triangles.size(); i += 3)
    trianglesToRecover.emplace_back(verts[triangles[i] - 1],
                                    verts[triangles[i + 1] - 1],
                                    verts[triangles[i + 2] - 1]);

  // the Delaunay tetrahedralization of the points by the 3D algorithm chosen,
  // in which the triangles are then recovered (HXT does both)
  std::vector<MTetrahedron *> tets;
  if(CTX::instance()->mesh.algo3d == ALGO_3D_HXT) {
    delaunayMeshIn3DHxt(verts, tets, trianglesToRecover);
  }
  else {
    if(CTX::instance()->mesh.algo3d == ALGO_3D_PDEL3D)
      delaunayMeshIn3DParallel(verts, tets);
    else
      delaunayMeshIn3D(verts, tets, true);
    if(tets.size() && trianglesToRecover.size() &&
       !recoverTrianglesInTetrahedra(verts, tets, trianglesToRecover)) {
      for(std::size_t i = 0; i < tets.size(); i++) delete tets[i];
      tets.clear();
    }
  }
  if(tets.empty()) {
    for(std::size_t i = 0; i < verts.size(); i++) delete verts[i];
    return;
  }

  if(verts.size() > coord.size() / 3) {
    // Steiner Points!
    for(std::size_t v = coord.size() / 3; v < verts.size(); ++v) {
      steiner.push_back(verts[v]->x());
      steiner.push_back(verts[v]->y());
      steiner.push_back(verts[v]->z());
    }
  }

  tetra.resize(4 * tets.size());
  for(std::size_t i = 0; i < tets.size(); i++) {
    MTetrahedron *t = tets[i];
    for(std::size_t j = 0; j < 4; j++)
      tetra[4 * i + j] = t->getVertex(j)->getIndex() + 1; // start at 1
  }
  for(std::size_t i = 0; i < verts.size(); i++) delete verts[i];
  for(std::size_t i = 0; i < tets.size(); i++) delete tets[i];
#else
  Msg::Error("Tetrahedralize requires the mesh module");
#endif
}

GMSH_API void gmsh::algorithm::refineTetrahedra(
  const std::vector<double> &coord, const std::vector<double> &sizeAtNode,
  const std::vector<std::size_t> &tetraIn, std::vector<double> &steiner,
  std::vector<std::size_t> &tetraOut)
{
  if(!_checkInit())
    return;

#if defined(HAVE_MESH)
  refineTetrahedraHxt(coord, sizeAtNode, tetraIn, steiner, tetraOut);
#else
  Msg::Error("RefineTetrahedra requires the mesh module");
#endif
}

// gmsh::plugin

GMSH_API void gmsh::plugin::setNumber(const std::string &name,
                                      const std::string &option,
                                      const double value)
{
  if(!_checkInit()) return;
#if defined(HAVE_PLUGINS)
  try {
    PluginManager::instance()->setPluginOption(name, option, value);
  } catch(const std::runtime_error &e) {
    Msg::Error("%s", e.what());
  }
#else
  Msg::Error("Views require the post-processing and plugin modules");
#endif
}

GMSH_API void gmsh::plugin::setNumbers(const std::string &name,
                                       const std::string &option,
                                       const std::vector<double> &values)
{
  if(!_checkInit()) return;
#if defined(HAVE_PLUGINS)
  try {
    PluginManager::instance()->setPluginOption(name, option, values);
  } catch(const std::runtime_error &e) {
    Msg::Error("%s", e.what());
  }
#else
  Msg::Error("Views require the post-processing and plugin modules");
#endif
}

GMSH_API void gmsh::plugin::setString(const std::string &name,
                                      const std::string &option,
                                      const std::string &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_PLUGINS)
  try {
    PluginManager::instance()->setPluginOption(name, option, value);
  } catch(const std::runtime_error &e) {
    Msg::Error("%s", e.what());
  }
#else
  Msg::Error("Views require the post-processing and plugin modules");
#endif
}

GMSH_API int gmsh::plugin::run(const std::string &name)
{
  if(!_checkInit()) return 0;
#if defined(HAVE_PLUGINS)
  // not in a try block: what the plugin throws is not about its name
  if(!PluginManager::instance()->find(name)) {
    Msg::Error("Unknown plugin '%s'", name.c_str());
    return 0;
  }
  return PluginManager::instance()->action(name, "Run", nullptr);
#else
  Msg::Error("Views require the post-processing and plugin modules");
  return 0;
#endif
}

GMSH_API void gmsh::plugin::load(const std::string &fileName)
{
  if(!_checkInit()) return;
#if defined(HAVE_PLUGINS)
  PluginManager::instance()->addPlugin(fileName);
#else
  Msg::Error("Views require the post-processing and plugin modules");
#endif
}

// gmsh::graphics

GMSH_API void gmsh::graphics::draw()
{
#if defined(HAVE_OPENGL)
  drawContext::global()->draw(false); // not rate-limited
#endif
}

// gmsh::fltk

#if defined(HAVE_FLTK)
static void _errorHandlerFltk(const char *fmt, ...)
{
  char str[5000];
  va_list args;
  va_start(args, fmt);
  vsnprintf(str, sizeof(str), fmt, args);
  va_end(args);
  Msg::Error("%s (FLTK internal error)", str);
}

static void _createFltk()
{
  if(!FlGui::available()) FlGui::create(_argc, _argv, false, _errorHandlerFltk);
}
#endif

GMSH_API void gmsh::fltk::initialize()
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  FlGui::setFinishedProcessingCommandLine();
  FlGui::check();
#else
  Msg::Error("Fltk not available");
#endif
}

GMSH_API void gmsh::fltk::finalize()
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  FlGui::destroy();
#else
  Msg::Error("Fltk not available");
#endif
}

GMSH_API int gmsh::fltk::isAvailable()
{
  if(!_checkInit()) return -1;
#if defined(HAVE_FLTK)
  return FlGui::available() ? 1 : 0;
#else
  return 0;
#endif
}

GMSH_API void gmsh::fltk::wait(const double time)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  if(time >= 0)
    FlGui::wait(time, true); // force
  else
    FlGui::wait(true); // force
#else
  Msg::Error("Fltk not available");
#endif
}

GMSH_API void gmsh::fltk::lock()
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  FlGui::lock();
#else
  Msg::Error("Fltk not available");
#endif
}

GMSH_API void gmsh::fltk::unlock()
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  FlGui::unlock();
#else
  Msg::Error("Fltk not available");
#endif
}

GMSH_API void gmsh::fltk::update()
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  FlGui::instance()->updateViews(true);
#else
  Msg::Error("Fltk not available");
#endif
}

GMSH_API void gmsh::fltk::awake(const std::string &action)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  FlGui::awake(action);
#else
  Msg::Error("Fltk not available");
#endif
}

GMSH_API void gmsh::fltk::run(const std::string &optionFileName)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  // launch the solver of a .pro file opened or merged before, as the
  // standalone graphical user interface does
  if(CTX::instance()->launchSolverAtStartup >= 0)
    selectSolver(CTX::instance()->launchSolverAtStartup);
  FlGui::instance()->run(optionFileName); // this calls draw() once
#else
  Msg::Error("Fltk not available");
#endif
}

#if defined(HAVE_FLTK)
static int selectionCode(char val)
{
  switch(val) {
  case 'q': return 0; // abort
  case 'l': return 1; // selected
  case 'r': return 2; // deselected
  case 'u': return 3; // undone last selection
  case 'e': return 4; // ended selection
  default: return -1; // unknown code
  }
}
#endif

GMSH_API int gmsh::fltk::selectEntities(vectorpair &dimTags, const int dim)
{
  if(!_checkInit()) return -1;
  dimTags.clear();
#if defined(HAVE_FLTK)
  _createFltk();
  char ret = 0;
  switch(dim) {
  case 0: ret = FlGui::instance()->selectEntity(ENT_POINT); break;
  case 1: ret = FlGui::instance()->selectEntity(ENT_CURVE); break;
  case 2: ret = FlGui::instance()->selectEntity(ENT_SURFACE); break;
  case 3: ret = FlGui::instance()->selectEntity(ENT_VOLUME); break;
  default: ret = FlGui::instance()->selectEntity(ENT_ALL); break;
  }
  if(!FlGui::available()) return 0; // GUI closed during selection
  for(std::size_t i = 0; i < FlGui::instance()->selected.vertices.size(); i++)
    dimTags.push_back(
      std::make_pair(0, FlGui::instance()->selected.vertices[i]->tag()));
  for(std::size_t i = 0; i < FlGui::instance()->selected.edges.size(); i++)
    dimTags.push_back(
      std::make_pair(1, FlGui::instance()->selected.edges[i]->tag()));
  for(std::size_t i = 0; i < FlGui::instance()->selected.faces.size(); i++)
    dimTags.push_back(
      std::make_pair(2, FlGui::instance()->selected.faces[i]->tag()));
  for(std::size_t i = 0; i < FlGui::instance()->selected.regions.size(); i++)
    dimTags.push_back(
      std::make_pair(3, FlGui::instance()->selected.regions[i]->tag()));
  return selectionCode(ret);
#else
  return 0;
#endif
}

GMSH_API int gmsh::fltk::selectElements(std::vector<std::size_t> &elementTags)
{
  if(!_checkInit()) return -1;
  elementTags.clear();
#if defined(HAVE_FLTK)
  _createFltk();
  char ret = FlGui::instance()->selectEntity(ENT_ALL, true);
  if(!FlGui::available()) return 0; // GUI closed during selection
  for(std::size_t i = 0; i < FlGui::instance()->selected.elements.size(); i++)
    elementTags.push_back(FlGui::instance()->selected.elements[i]->getNum());
  return selectionCode(ret);
#else
  return 0;
#endif
}

GMSH_API int gmsh::fltk::selectViews(std::vector<int> &viewTags)
{
  if(!_checkInit()) return -1;
  viewTags.clear();
#if defined(HAVE_FLTK)
  _createFltk();
  char ret = FlGui::instance()->selectEntity(ENT_ALL);
  if(!FlGui::available()) return 0; // GUI closed during selection
  for(std::size_t i = 0; i < FlGui::instance()->selected.views.size(); i++)
    viewTags.push_back(FlGui::instance()->selected.views[i]->getTag());
  return selectionCode(ret);
#else
  return 0;
#endif
}

GMSH_API int gmsh::fltk::pick(vectorpair &dimTags,
                              std::vector<std::size_t> &elementTags,
                              std::vector<int> &viewTags, const double x,
                              const double y, const int dim,
                              const bool elements, const int w, const int h)
{
  if(!_checkInit()) return -1;
  dimTags.clear();
  elementTags.clear();
  viewTags.clear();
#if defined(HAVE_FLTK)
  _createFltk();
  if(!FlGui::available()) return 0;
  openglWindow *gl = FlGui::instance()->getCurrentOpenglWindow();
  if(!gl) return 0;
  int type = ENT_ALL;
  switch(dim) {
  case 0: type = ENT_POINT; break;
  case 1: type = ENT_CURVE; break;
  case 2: type = ENT_SURFACE; break;
  case 3: type = ENT_VOLUME; break;
  default: break;
  }
  scenePicks picks;
  bool ret = gl->pick(type, CTX::instance()->mesh.draw ? true : false, true,
                      (int)x, (int)y, w, h, picks, elements);
  const std::vector<GVertex *> &vertices = picks.vertices;
  const std::vector<GEdge *> &edges = picks.edges;
  const std::vector<GFace *> &faces = picks.faces;
  const std::vector<GRegion *> &regions = picks.regions;
  const std::vector<MElement *> &ele = picks.elements;
  const std::vector<PView *> &views = picks.views;
  for(std::size_t i = 0; i < vertices.size(); i++)
    dimTags.push_back(std::make_pair(0, vertices[i]->tag()));
  for(std::size_t i = 0; i < edges.size(); i++)
    dimTags.push_back(std::make_pair(1, edges[i]->tag()));
  for(std::size_t i = 0; i < faces.size(); i++)
    dimTags.push_back(std::make_pair(2, faces[i]->tag()));
  for(std::size_t i = 0; i < regions.size(); i++)
    dimTags.push_back(std::make_pair(3, regions[i]->tag()));
  for(std::size_t i = 0; i < ele.size(); i++)
    elementTags.push_back(ele[i]->getNum());
  for(std::size_t i = 0; i < views.size(); i++)
    viewTags.push_back(views[i]->getTag());
  return ret ? 1 : 0;
#else
  return 0;
#endif
}

GMSH_API void gmsh::fltk::splitCurrentWindow(const std::string &how,
                                             const double ratio)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  if(how == "h")
    FlGui::instance()->splitCurrentOpenglWindow('h', ratio);
  else if(how == "v")
    FlGui::instance()->splitCurrentOpenglWindow('v', ratio);
  else if(how == "u")
    FlGui::instance()->splitCurrentOpenglWindow('u');
  else {
    Msg::Error("Unknown window splitting method '%s'", how.c_str());
  }
#endif
}

GMSH_API void gmsh::fltk::setCurrentWindow(const int windowIndex)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  FlGui::instance()->setCurrentOpenglWindow(windowIndex);
#endif
}

GMSH_API void gmsh::fltk::setStatusMessage(const std::string &message,
                                           const bool graphics)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  FlGui::instance()->setStatus(message, graphics);
#endif
}

GMSH_API void gmsh::fltk::showContextWindow(const int dim, const int tag)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  FlGui::instance()->showOnelabContext(dim, tag);
#endif
}

GMSH_API void gmsh::fltk::openTreeItem(const std::string &name)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  FlGui::instance()->openTreeItem(name);
#endif
}

GMSH_API void gmsh::fltk::closeTreeItem(const std::string &name)
{
  if(!_checkInit()) return;
#if defined(HAVE_FLTK)
  _createFltk();
  FlGui::instance()->closeTreeItem(name);
#endif
}

// gmsh::parser

GMSH_API void gmsh::parser::getNames(std::vector<std::string> &names,
                                     const std::string &search)
{
  if(!_checkInit()) return;
  names.clear();
#if defined(HAVE_PARSER)
  if(search.empty()) {
    for(auto &p : gmsh_yysymbols) names.push_back(p.first);
    for(auto &p : gmsh_yystringsymbols) names.push_back(p.first);
  }
  else {
    try {
      for(auto &p : gmsh_yysymbols) {
        if(std::regex_search(p.first, std::regex(search)))
          names.push_back(p.first);
      }
      for(auto &p : gmsh_yystringsymbols) {
        if(std::regex_search(p.first, std::regex(search)))
          names.push_back(p.first);
      }
    } catch(...) {
    }
  }
#else
  Msg::Error("Parser not available");
#endif
}

GMSH_API void gmsh::parser::setNumber(const std::string &name,
                                      const std::vector<double> &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_PARSER)
  gmsh_yysymbol &s(gmsh_yysymbols[name]);
  s.list = (value.size() != 1);
  s.value = value;
#else
  Msg::Error("Parser not available");
#endif
}

GMSH_API void gmsh::parser::getNumber(const std::string &name,
                                      std::vector<double> &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_PARSER)
  value = gmsh_yysymbols[name].value;
#else
  value.clear();
  Msg::Error("Parser not available");
#endif
}

GMSH_API void gmsh::parser::setString(const std::string &name,
                                      const std::vector<std::string> &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_PARSER)
  gmsh_yystringsymbols[name] = value;
#else
  Msg::Error("Parser not available");
#endif
}

GMSH_API void gmsh::parser::getString(const std::string &name,
                                      std::vector<std::string> &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_PARSER)
  value = gmsh_yystringsymbols[name];
#else
  value.clear();
  Msg::Error("Parser not available");
#endif
}

GMSH_API void gmsh::parser::clear(const std::string &name)
{
  if(!_checkInit()) return;
#if defined(HAVE_PARSER)
  if(name.empty()) {
    gmsh_yysymbols.clear();
    gmsh_yystringsymbols.clear();
  }
  else {
    {
      auto it = gmsh_yysymbols.find(name);
      if(it != gmsh_yysymbols.end()) gmsh_yysymbols.erase(it);
    }
    {
      auto it = gmsh_yystringsymbols.find(name);
      if(it != gmsh_yystringsymbols.end()) gmsh_yystringsymbols.erase(it);
    }
  }
#else
  Msg::Error("Parser not available");
#endif
}

GMSH_API void gmsh::parser::parse(const std::string &fileName)
{
  if(!_checkInit()) return;
#if defined(HAVE_PARSER)
  ParseFile(fileName, true, true);
#else
  Msg::Error("Parser not available");
#endif
}

// gmsh::onelab

GMSH_API void gmsh::onelab::set(const std::string &data,
                                const std::string &format)
{
  if(!_checkInit()) return;
#if defined(HAVE_ONELAB)
  if(format == "json") {
    if(!::onelab::server::instance()->fromJSON(data))
      Msg::Error("Could not parse json data '%s'", data.c_str());
  }
  else
    Msg::Error("Unknown data format");
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::get(std::string &data, const std::string &name,
                                const std::string &format)
{
  if(!_checkInit()) return;
  data.clear();
#if defined(HAVE_ONELAB)
  if(name.empty()) {
    if(format == "json")
      ::onelab::server::instance()->toJSON(data, "Gmsh");
    else
      Msg::Error("Unknown data format");
  }
  else {
    std::vector<::onelab::number> ps;
    ::onelab::server::instance()->get(ps, name);
    if(ps.size()) {
      if(format == "json")
        data = ps[0].toJSON();
      else
        data = ps[0].toChar();
    }
    else {
      std::vector<::onelab::string> ps2;
      ::onelab::server::instance()->get(ps2, name);
      if(ps2.size()) {
        if(format == "json")
          data = ps2[0].toJSON();
        else
          data = ps2[0].toChar();
      }
    }
  }
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::getNames(std::vector<std::string> &names,
                                     const std::string &search)
{
  if(!_checkInit()) return;
  names.clear();
#if defined(HAVE_ONELAB)
  ::onelab::server::instance()->getParameterNames(names, search);
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::setNumber(const std::string &name,
                                      const std::vector<double> &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_ONELAB)
  ::onelab::number p(name);
  std::vector<::onelab::number> ps;
  ::onelab::server::instance()->get(ps, name);
  if(ps.size()) p = ps[0];
  p.setValues(value);
  ::onelab::server::instance()->set(p, "Gmsh");
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::getNumber(const std::string &name,
                                      std::vector<double> &value)
{
  if(!_checkInit()) return;
  value.clear();
#if defined(HAVE_ONELAB)
  std::vector<::onelab::number> ps;
  ::onelab::server::instance()->get(ps, name);
  if(ps.size()) value = ps[0].getValues();
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::setString(const std::string &name,
                                      const std::vector<std::string> &value)
{
  if(!_checkInit()) return;
#if defined(HAVE_ONELAB)
  ::onelab::string p(name);
  std::vector<::onelab::string> ps;
  ::onelab::server::instance()->get(ps, name);
  if(ps.size()) p = ps[0];
  p.setValues(value);
  ::onelab::server::instance()->set(p, "Gmsh");
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::getString(const std::string &name,
                                      std::vector<std::string> &value)
{
  if(!_checkInit()) return;
  value.clear();
#if defined(HAVE_ONELAB)
  std::vector<::onelab::string> ps;
  ::onelab::server::instance()->get(ps, name);
  if(ps.size()) value = ps[0].getValues();
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API int gmsh::onelab::getChanged(const std::string &name)
{
  if(!_checkInit()) return 0;
#if defined(HAVE_ONELAB)
  return ::onelab::server::instance()->getChanged(name);
#else
  Msg::Error("ONELAB not available");
  return 0;
#endif
}

GMSH_API void gmsh::onelab::setChanged(const std::string &name, const int value)
{
  if(!_checkInit()) return;
#if defined(HAVE_ONELAB)
  ::onelab::server::instance()->setChanged(value, name);
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::clear(const std::string &name)
{
  if(!_checkInit()) return;
#if defined(HAVE_ONELAB)
  ::onelab::server::instance()->clear(name);
#else
  Msg::Error("ONELAB not available");
#endif
}

GMSH_API void gmsh::onelab::run(const std::string &name,
                                const std::string &command)
{
  if(!_checkInit()) return;
#if defined(HAVE_ONELAB)
  onelabUtils::runClient(name, command);
#endif
}

// gmsh::logger

GMSH_API void gmsh::logger::write(const std::string &message,
                                  const std::string &level)
{
  if(!_checkInit()) return;
  if(level == "error")
    Msg::Error("%s", message.c_str());
  else if(level == "warning")
    Msg::Warning("%s", message.c_str());
  else
    Msg::Info("%s", message.c_str());
}

class apiMsg : public GmshMessage {
private:
  std::vector<std::string> _log;

public:
  apiMsg() {}
  virtual void operator()(std::string level, std::string message)
  {
#pragma omp critical(apiMsg)
    _log.push_back(level + ": " + message);
  }
  void get(std::vector<std::string> &log) const { log = _log; }
};

GMSH_API void gmsh::logger::start()
{
  if(!_checkInit()) return;
  GmshMessage *msg = Msg::GetCallback();
  if(msg) { Msg::Warning("Logger already started - ignoring"); }
  else {
    msg = new apiMsg();
    Msg::SetCallback(msg);
  }
}

GMSH_API void gmsh::logger::get(std::vector<std::string> &log)
{
  if(!_checkInit()) return;
  apiMsg *msg = dynamic_cast<apiMsg *>(Msg::GetCallback());
  if(msg) { msg->get(log); }
  else {
    log.clear();
  }
}

GMSH_API void gmsh::logger::stop()
{
  if(!_checkInit()) return;
  GmshMessage *msg = Msg::GetCallback();
  if(msg) {
    delete msg;
    Msg::SetCallback(nullptr);
  }
  else {
    Msg::Warning("Logger not started - ignoring");
  }
}

GMSH_API double gmsh::logger::getWallTime()
{
  if(!_checkInit()) return -1;
  return TimeOfDay();
}

GMSH_API double gmsh::logger::getCpuTime()
{
  if(!_checkInit()) return -1;
  return Cpu();
}

GMSH_API double gmsh::logger::getMemory()
{
  if(!_checkInit()) return -1;
  return GetMemoryUsage() / 1024. / 1024.;
}

GMSH_API double gmsh::logger::getTotalMemory()
{
  if(!_checkInit()) return -1;
  return TotalRam();
}

GMSH_API void gmsh::logger::getLastError(std::string &message)
{
  if(!_checkInit()) return;
  message = Msg::GetLastError();
}
