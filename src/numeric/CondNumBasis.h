// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef CONDNUMBASIS_H
#define CONDNUMBASIS_H

#include <map>
#include <vector>
#include "JacobianBasis.h"
#include "fullMatrix.h"

class CondNumBasis {
private:
  const GradientBasis *_gradBasis;

  const int _tag, _dim, _condNumOrder;

  fullVector<double> dPrimBaryShape_dX, dPrimBaryShape_dY, dPrimBaryShape_dZ;

  int _nCondNumNodes;
  int _nMapNodes, _nPrimMapNodes;
  // for the 3D elements with at most 8 mapping nodes: the mapping nodes of
  // nonzero shape function gradients at each condition number node, in
  // increasing order, from _stencil[_stencilStart[i]], with the gradients
  struct StencilTerm {
    int node;
    double dX, dY, dZ;
  };
  std::vector<int> _stencilStart;
  std::vector<StencilTerm> _stencil;
  // Full tensor-product hexahedra and prisms: reference coefficients of the
  // high-order nodes on the affine map of the primary corners.
  int _affineType = 0;
  std::vector<double> _affineCoef;

public:
  CondNumBasis(int tag, int cnOrder = -1);

  inline int getCondNumOrder() const { return _condNumOrder; }
  inline int getNumCondNumNodes() const { return _nCondNumNodes; }
  inline int getNumMapNodes() const { return _nMapNodes; }
  inline int getNumPrimMapNodes() const { return _nPrimMapNodes; }

  static int condNumOrder(int tag);
  static int condNumOrder(int parentType, int order);

  inline void getInvCondNum(const fullMatrix<double> &nodesXYZ,
                            fullVector<double> &invCond) const
  {
    getInvCondNumGeneral(_nCondNumNodes, _gradBasis->dShapeIdealMat_dX,
                         _gradBasis->dShapeIdealMat_dY,
                         _gradBasis->dShapeIdealMat_dZ, nodesXYZ, invCond);
  }
  inline void getSignedInvCondNum(const fullMatrix<double> &nodesXYZ,
                                  const fullMatrix<double> &normals,
                                  fullVector<double> &invCond) const
  {
    getSignedInvCondNumGeneral(_nCondNumNodes, _gradBasis->dShapeIdealMat_dX,
                               _gradBasis->dShapeIdealMat_dY,
                               _gradBasis->dShapeIdealMat_dZ, nodesXYZ, normals,
                               invCond);
  }
  // The range of the signed inverse condition number of a 3D element, as
  // getSignedInvCondNum but without allocating and multiplying dynamic
  // matrices, which dominates for elements of a few nodes (the vertex
  // relocation of hex-dominant meshes, the quality of a mesh). Returns false
  // for trihedra and for elements of other dimensions.
  bool getSignedInvCondNumRange3D(const double (*nodesXYZ)[3], double &iCNMin,
                                  double &iCNMax) const;
  // The minimum of the signed inverse condition number of such an element
  // at the condition number nodes depending on mapping node 'node' (with),
  // or at the others (!with); 1.e22 if none. With both, the minimum of
  // getSignedInvCondNumRange3D.
  bool getSignedInvCondNumMin3D(const double (*nodesXYZ)[3], int node,
                                bool with, double &iCNMin) const;
  inline void getInvCondNumAndGradients(const fullMatrix<double> &nodesXYZ,
                                        fullMatrix<double> &IDI) const
  {
    getInvCondNumAndGradientsGeneral(
      _nCondNumNodes, _gradBasis->dShapeIdealMat_dX,
      _gradBasis->dShapeIdealMat_dY, _gradBasis->dShapeIdealMat_dZ, nodesXYZ,
      IDI);
  }
  inline void
  getSignedInvCondNumAndGradients(const fullMatrix<double> &nodesXYZ,
                                  const fullMatrix<double> &normals,
                                  fullMatrix<double> &IDI) const
  {
    getSignedInvCondNumAndGradientsGeneral(
      _nCondNumNodes, _gradBasis->dShapeIdealMat_dX,
      _gradBasis->dShapeIdealMat_dY, _gradBasis->dShapeIdealMat_dZ, nodesXYZ,
      normals, IDI);
  }

private:
  template <bool sign>
  void getInvCondNumGeneral(int nCondNumNodes,
                            const fullMatrix<double> &dSMat_dX,
                            const fullMatrix<double> &dSMat_dY,
                            const fullMatrix<double> &dSMat_dZ,
                            const fullMatrix<double> &nodesXYZ,
                            const fullMatrix<double> &normals,
                            fullVector<double> &invCond) const;
  void getInvCondNumGeneral(int nCondNumNodes,
                            const fullMatrix<double> &dSMat_dX,
                            const fullMatrix<double> &dSMat_dY,
                            const fullMatrix<double> &dSMat_dZ,
                            const fullMatrix<double> &nodesXYZ,
                            fullVector<double> &invCond) const;
  void getSignedInvCondNumGeneral(int nCondNumNodes,
                                  const fullMatrix<double> &dSMat_dX,
                                  const fullMatrix<double> &dSMat_dY,
                                  const fullMatrix<double> &dSMat_dZ,
                                  const fullMatrix<double> &nodesXYZ,
                                  const fullMatrix<double> &normals,
                                  fullVector<double> &invCond) const;

  template <bool sign>
  void getInvCondNumAndGradientsGeneral(int nCondNumNodes,
                                        const fullMatrix<double> &dSMat_dX,
                                        const fullMatrix<double> &dSMat_dY,
                                        const fullMatrix<double> &dSMat_dZ,
                                        const fullMatrix<double> &nodesXYZ,
                                        const fullMatrix<double> &normals,
                                        fullMatrix<double> &IDI) const;
  void getInvCondNumAndGradientsGeneral(
    int nCondNumNodes, // No normal given -> unsigned measure
    const fullMatrix<double> &dSMat_dX, const fullMatrix<double> &dSMat_dY,
    const fullMatrix<double> &dSMat_dZ, const fullMatrix<double> &nodesXYZ,
    fullMatrix<double> &IDI) const;
  void getSignedInvCondNumAndGradientsGeneral(
    int nCondNumNodes, // Normals given -> signed measure
    const fullMatrix<double> &dSMat_dX, const fullMatrix<double> &dSMat_dY,
    const fullMatrix<double> &dSMat_dZ, const fullMatrix<double> &nodesXYZ,
    const fullMatrix<double> &normals, fullMatrix<double> &IDI) const;
};

#endif
