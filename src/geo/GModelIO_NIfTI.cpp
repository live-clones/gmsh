// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <stdio.h>
#include <string>
#include <algorithm>
#include <sstream>
#include "GmshConfig.h"
#include "GModel.h"
#include "OS.h"
#include "MLine.h"
#include "MTriangle.h"
#include "MQuadrangle.h"
#include "MVertexRTree.h"
#include "discreteFace.h"
#include "StringUtils.h"
#include "Context.h"

#ifdef HAVE_NII2MESH

#include "src/nifti1.h"
extern "C" {
float *load_nii(const char *fnm, nifti_1_header *hdr);
#include "src/meshify.h"
#include "src/quadric.h"
#include "src/isolevel.h"
}

int GModel::readNII(const std::string &name, float isolevel,
                    int isoDarkMediumBright123, float reduceFraction,
                    int preSmooth, bool onlyLargest, bool fillBubbles,
                    int postSmooth)
{
  nifti_1_header hdr;
  float *img = load_nii(name.c_str(), &hdr);
  int nvox = (hdr.dim[1] * hdr.dim[2] * hdr.dim[3]);
  if(isoDarkMediumBright123 !=
     0) // user did not provide numeric isosurface brightness
    isolevel = setThreshold(img, nvox, isoDarkMediumBright123);
  vec3d *pts = NULL;
  vec3i *tris = NULL;
  int ntri, npt;
  size_t dim[3] = {(size_t)hdr.dim[1], (size_t)hdr.dim[2], (size_t)hdr.dim[3]};
  int originalMC = 0;
  // marching cubes...
  if(meshify(img, dim, originalMC, isolevel, &tris, &pts, &ntri, &npt,
             preSmooth, onlyLargest, fillBubbles, 0) != EXIT_SUCCESS)
    return -1;

  int quality = 2;

  apply_sform(tris, pts, ntri, npt, hdr.srow_x, hdr.srow_y, hdr.srow_z);
  if(postSmooth > 0)
    laplacian_smoothHC(pts, tris, npt, ntri, 0.1, 0.5, postSmooth, true);
  if((reduceFraction < 1.0) || (quality > 1)) { // lossless for high quality
    double agressiveness = 7.0; // 7 = default for Simplify.h
    if(quality == 0) // fast
      agressiveness = 8.0;
    if(quality == 2) // best
      agressiveness = 5.0;
    int target_count = round((float)ntri * reduceFraction);
    quadric_simplify_mesh(&pts, &tris, &npt, &ntri, target_count, agressiveness,
                          0, (quality > 1));
  }

  GFace *face = new discreteFace(this, getMaxElementaryNumber(2) + 1);
  add(face);

  std::vector<MVertex *> vertices;

  for(int i = 0; i < npt; i++)
    vertices.push_back(new MVertex(pts[i].x, pts[i].y, pts[i].z));

  for(int i = 0; i < ntri; i++)
    face->triangles.push_back(new MTriangle(
      vertices[tris[i].x], vertices[tris[i].y], vertices[tris[i].z]));

  _associateEntityWithMeshVertices();

  _storeVerticesInEntities(vertices); // will delete unused vertices

  free(tris);
  free(pts);
  return 1;
}

#else

int GModel::readNII(const std::string &name, float isolevel,
                    int isoDarkMediumBright123, float reduceFraction,
                    int preSmooth, bool onlyLargest, bool fillBubbles,
                    int postSmooth)
{
  Msg::Warning("Gmsh must be compiled with nifti to load  Neuroimaging "
               "Informatics Technology Initiative (NII) files");
  return -1;
}

#endif
