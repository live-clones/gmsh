// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <stdlib.h>
#include <string.h>
#include "GmshConfig.h"
#include "Context.h"
#include "OS.h"
#include "GmshMessage.h"
#include "GamePad.h"

#if defined(HAVE_FLTK)
#include <FL/Fl.H>
#endif

CTX::CTX()
{
  // Warning: this does not initialize all the variables; for all the options
  // that have default values that job is left to InitOptions() - which calls
  // init()
  init();
}

CTX::~CTX()
{
  if(gamepad) delete gamepad;
}

void CTX::init()
{
  // initialize everything that has no default value in DefaultOptions.h
  debugSurface = -1;

  short int word = 0x0001;
  char *byte = (char*)&word;
  bigEndian = (byte[0] ? 0 : 1);

  // on Windows don't accept the top directory or anything partially expanded
  // like Settings\%USERPROFILE%
  auto dir = [](const char *var) {
    std::string d = GetEnvironmentVar(var);
#if defined(WIN32)
    if(d == "/" || d.find_first_of("%$") != std::string::npos) d.clear();
#endif
    return d;
  };
  if(homeDir.empty()) homeDir = dir("GMSH_HOME");
#if defined(WIN32)
  if(homeDir.empty()) homeDir = dir("APPDATA");
#else
  if(homeDir.empty()) homeDir = dir("HOME");
#endif
  if(homeDir.empty()) homeDir = dir("TMP");
  if(homeDir.empty()) homeDir = dir("TEMP");
  int len = homeDir.size();
  if(len && homeDir[len - 1] != '/') homeDir += "/";

  batch = batchAfterMesh = 0;
  batchSomeValue = 0;
  outputFileName = "";
  bgmFileName = "";
  createAppendMeshStatReport = 0;
  launchSolverAtStartup = -1;
  lc = 1.;
  min[0] = min[1] = min[2] = max[2] = 0.;
  max[0] = max[1] = 1.; // for nice view when adding point in new model
  cg[0] = cg[1] = cg[2] = 0.;
  polygonOffset = 0;
  printing = 0;
  mesh.timer[0] = mesh.timer[1] = mesh.timer[2] = 0.;
  mesh.minQuality = mesh.avgQuality = 0.;
  drawRotationCenter = 0;
  geom.draw = 1;
  mesh.draw = 1;
  post.draw = 1;
  post.combineTime = 0; // try to combineTime views at startup
  lock = 0; // very primitive locking
  fileread = false;

  geom.autoExtrude = 0; // FIXME: temporary for auto-extrude testing

  glFontEnum = 0; // Helvetica
  guiDark = 0;
  forcedBBox = 0;
  hideUnselected = 0;
  numWindows = numTiles = 1;
  deltaFontSize = 0;
  recentFiles.resize(10);
  gamepad = nullptr;
  mesh.switchElementTags = 0;
  terminal = 0;
  detachedProcess = 1;

  // need to initialize these too, since the corresponding opt_XXX routines use
  // the current value to detect changes
  for(int d = 0; d < 4; d++) mesh.stamp[d] = 0;
  for(int d = 0; d < 4; d++) geom.stamp[d] = 0;
  entityColorsStamp = entityVisibilityStamp = meshContentStamp = 0;
  entitiesStamp = meshElementsStamp = 0;
  mesh.qualityInf = mesh.qualitySup = mesh.qualityType = 0;
  mesh.radiusInf = mesh.radiusSup = 0;
  mesh.lines = mesh.triangles = mesh.tetrahedra = mesh.quadrangles = 0;
  mesh.prisms = mesh.pyramids = mesh.hexahedra = mesh.trihedra = 0;
  mesh.volumeEdges = mesh.volumeFaces = mesh.surfaceEdges = mesh.surfaceFaces = 0;
  mesh.hoOptimize = mesh.smoothNormals = 0;
  mesh.explode = mesh.angleSmoothNormals = 0.;
  mesh.numSubEdges = 0;
  mesh.colorCarousel = 0;
  color.mesh.tangents = color.mesh.tetrahedron = color.mesh.triangle = 0;
  color.mesh.prism = color.mesh.pyramid = color.mesh.hexahedron = color.mesh.trihedron = 0;
  color.mesh.tangents = color.mesh.line = color.mesh.quadrangle = 0;
  for (int i = 0; i < 20; i++)
    color.mesh.carousel[i] = 0;
  mesh.optimize = mesh.optimizeNetgen = 0;
  mesh.refineSteps = mesh.scalingFactor = mesh.lcFactor = mesh.lcMin = mesh.lcMax = 0;
  mesh.toleranceEdgeLength = mesh.toleranceInitialDelaunay = 0;
  mesh.lcFromCurvature = mesh.lcFromPoints = mesh.lcExtendFromBoundary = 0;
  mesh.lcFromParametricPoints = 0;
  mesh.lcFromCurvatureDeviation = 0;
  mesh.lcIntegrationPrecision = mesh.randFactor = 0;
  mesh.algo2d = mesh.algo3d = mesh.algoRecombine = mesh.recombineAll = 0;
  mesh.recombine3DAll = mesh.algoSubdivide = mesh.meshOnlyVisible = 0;
  mesh.minCircleNodes = mesh.order = 0;
  mesh.secondOrderLinear = mesh.secondOrderIncomplete = 0;
  mesh.lightLines = 2;
}

CTX *CTX::_instance = nullptr;

CTX *CTX::_create()
{
  if(!_instance) _instance = new CTX();
  return _instance;
}

double CTX::graphicsCacheMB()
{
  double mb = graphicsCacheSize;
  if(mb <= 0.) {
    mb = TotalRam() / 32.;
    if(mb > 1024.) mb = 1024.;
    if(mb < 64.) mb = 64.;
  }
  return mb;
}

unsigned int CTX::packColor(int R, int G, int B, int A)
{
  if(bigEndian)
    return ( (unsigned int)((R)<<24 | (G)<<16 | (B)<<8 | (A)) );
  else
    return ( (unsigned int)((A)<<24 | (B)<<16 | (G)<<8 | (R)) );
}

int CTX::unpackRed(unsigned int X)
{
  if(bigEndian)
    return ( ( (X) >> 24 ) & 0xff );
  else
    return ( (X) & 0xff );
}

int CTX::unpackGreen(unsigned int X)
{
  if(bigEndian)
    return ( ( (X) >> 16 ) & 0xff );
  else
    return ( ( (X) >> 8 ) & 0xff );
}

int CTX::unpackBlue(unsigned int X)
{
  if(bigEndian)
    return ( ( (X) >> 8 ) & 0xff );
  else
    return ( ( (X) >> 16 ) & 0xff );
}

int CTX::unpackAlpha(unsigned int X)
{
  if(bigEndian)
    return ( (X) & 0xff );
  else
    return ( ( (X) >> 24 ) & 0xff );
}

int CTX::numThreadsFor(std::size_t num, std::size_t worthIt) const
{
  if(num < worthIt) return 1;
  return numThreads ? numThreads : Msg::GetMaxThreads();
}

int CTX::numThreads3D() const
{
  if(mesh.maxNumThreads3D > 0) return mesh.maxNumThreads3D;
  return numThreads ? numThreads : Msg::GetMaxThreads();
}

bool modelBusy()
{
  if(!CTX::instance()->lock) return false;
  Msg::Info("I'm busy! Ask me that later...");
  return true;
}
