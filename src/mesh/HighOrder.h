// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef HIGH_ORDER_H
#define HIGH_ORDER_H

#include <vector>

class GModel;
class MElement;

void SetOrder1(GModel *m, bool onlyVisible = false, bool skipDiscrete = false);
void SetOrderN(GModel *m, int order, bool linear = true,
               bool incomplete = false, bool onlyVisible = false);
// report the distortion of the curved triangles and quadrangles, and of the
// curved tetrahedra, hexahedra, prisms and pyramids; `bad' gets the invalid
// ones
void checkHighOrderSurfaceMesh(const char *cc, GModel *m,
                               std::vector<MElement *> &bad, double &minJGlob);
void checkHighOrderVolumeMesh(const char *cc, GModel *m,
                              std::vector<MElement *> &bad, double &minJGlob);

#endif
