// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef EXTRUDE_PARAMS_H
#define EXTRUDE_PARAMS_H

#include <vector>
#include <map>
#include <memory>
#include <string>
#include "SmoothData.h"
#include "SPoint3.h"
#include "MElement.h"

// geo.Mode
#define EXTRUDED_ENTITY 1
#define COPIED_ENTITY 2

// geo.Type
#define TRANSLATE 1
#define ROTATE 2
#define TRANSLATE_ROTATE 3
#define BOUNDARY_LAYER 4
#define SWEEP 5

// The motion of the points of a swept profile (an OpenCASCADE pipe or offset):
// move() takes a point of the profile at the fraction a of the sweep to where
// it is at the fraction b
class ExtrudeLaw {
public:
  virtual ~ExtrudeLaw() {}
  virtual void move(double a, double b, double &x, double &y,
                    double &z) const = 0;
};

class ExtrudeParams {
public:
  ExtrudeParams(int Mode = EXTRUDED_ENTITY);
  void fill(int type, double T0, double T1, double T2, double A0, double A1,
            double A2, double X0, double X1, double X2, double angle);
  double u(int iLayer, int iElemLayer);
  void Extrude(int iLayer, int iElemLayer, double &dx, double &dy, double &dz);
  void Extrude(double t, double &x, double &y, double &z);
  // element layers: n[i] elements in layer i, which ends at the cumulative
  // height h[i] (uniform layers if h is empty); h ends at 1 (the end of the
  // extrusion) if top is set, i.e. for all but boundary layers, whose heights
  // can also be negative
  static bool checkLayers(const std::vector<int> &n,
                          const std::vector<double> &h, bool top);
  // set the element layers if they are valid
  bool setLayers(const std::vector<int> &n, const std::vector<double> &h);
  struct {
    bool ExtrudeMesh;
    bool Recombine;
    int NbLayer;
    std::vector<int> NbElmLayer;
    std::vector<double> hLayer;
    // determines if a layer is scaled by source grid size (1) or not (0)...only
    // meant for boundary layers
    bool ScaleLast;
    // the element size along the extrusion, instead of layers, for the
    // automatic extrusion of volumes (0: none)
    double Size;
    std::map<int, std::pair<double, std::vector<int> > > Holes;
    int ViewIndex, BoundaryLayerIndex;
  } mesh;
  struct {
    int Mode;
    int Type;
    int Source;
    double trans[3];
    double axe[3], pt[3], angle;
    // SWEEP: the part [range[0], range[1]] of the sweep the entity spans
    double range[2];
    // SWEEP: the source as a chain of curves (signed tags, in order), if
    // several, for a surface extruded from them or a curve copied from them
    std::vector<int> chain;
  } geo;
  // SWEEP: the motion, shared by the entities of the sweep
  std::shared_ptr<ExtrudeLaw> law;
  void fillSweep(std::shared_ptr<ExtrudeLaw> l, double a, double b);

  // to scale last layer size locally. If one section of the boundary layer
  // index = 0 or 1 is not supposed to be scaled...that section's normals will
  // have scaleFactor = 1.0 (exactly 1.0 to all sig figs) ...however, if that
  // non-scaled section borders a scaled section, the boundary normals will
  // extrude consistently (an average of scaled and non-scaled heights).
  static bool calcLayerScaleFactor[2]; // give a global awareness of whether
                                       // last layer scaling is to be used.
  static smooth_data *normals[2];
  static std::vector<SPoint3> normalsCoherence;
};

#endif
