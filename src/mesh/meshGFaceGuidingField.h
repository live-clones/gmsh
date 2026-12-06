// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MESH_GFACE_GUIDING_FIELD_H
#define MESH_GFACE_GUIDING_FIELD_H

// What the packing of parallelograms (Mesh.Algorithm = 9) needs before and
// after it places its points: the background mesh of the model and the
// guiding field (a scaled cross field) computed on it, and the quad patterns
// of simple faces.

class GModel;
class GFace;

// Build the background mesh and the guiding field of gm, which contains the
// CAD and/or the meshes. Returns 0 on success.
//
// overwriteGModelMesh: delete the existing mesh and rebuild it from the CAD
// deleteGModelMeshAfter: delete the GModel mesh once the background mesh is
//   built
// overwriteField: overwrite the existing background field
// N: the N-symmetry field invariance, 4 for cross and 6 for asterisk fields
int BuildBackgroundMeshAndGuidingField(GModel *gm,
                                       bool overwriteGModelMesh = false,
                                       bool deleteGModelMeshAfter = false,
                                       bool overwriteField = false,
                                       int N = 4);

// Check whether a background mesh and a guiding field exist, which cover the
// surfaces to mesh.
bool backgroundMeshAndGuidingFieldExists(GModel *gm);

// Remesh the quad mesh of gf with a quad pattern if the face is simple (a
// topological disk with a few corners, nothing embedded). The pattern only
// depends on the meshes of the curves: it does not follow the size map inside
// the face. True if the mesh was replaced.
//
// minimumQualityRequired: the new mesh is taken if its minimum quality (SICN)
// is above this value and not below the one of the mesh it replaces
bool quadMeshingOfSimpleFaceWithPattern(GFace *gf,
                                        double minimumQualityRequired);

#endif
