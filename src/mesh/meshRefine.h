// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MESH_REFINE_H
#define MESH_REFINE_H

class GModel;

// keepFreeTransfinite: do not split the transfinite curves that bound no
// surface (the subdivision of Mesh.SubdivisionAlgorithm only needs to keep
// the mesh conforming)
void RefineMesh(GModel *m, bool linear, bool splitIntoQuads = false,
                bool splitIntoHexas = false, bool keepFreeTransfinite = false);
void BarycentricRefineMesh(GModel *m);

#endif
