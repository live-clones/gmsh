// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MELEMENT_BOXTREE_H
#define MELEMENT_BOXTREE_H

#include <vector>

class BoxTree;
class GModel;
class MElement;

// The bounding box of a mesh element (the hull of its Bezier control points
// when it is curved), 1% thicker.
void MElementBB(void *a, double *min, double *max);

class MElementBoxTree {
private:
  BoxTree *_boxTree[4]; // one per dimension
  int _maxOrder;
  // the largest tolerance of a lenient search: 1, or 0.1 for a box tree built
  // from a list of elements
  double _maxTol;
  void _insert(MElement *e);
  void _find(double *P, int dim, double tol, bool onlyFirst,
             std::vector<MElement *> &e) const;
  void _find(double *P, int dim, double tol, bool strict, bool onlyFirst,
             std::vector<MElement *> &e) const;

public:
  MElementBoxTree(GModel *);
  MElementBoxTree(const std::vector<MElement *> &);
  ~MElementBoxTree();
  // Get an element of dimension dim (of highest dimension if dim == -1)
  // containing the point, i.e. in its reference element enlarged by tol
  // (Mesh.ToleranceReferenceElement if negative), and for a curve or a
  // surface in space no farther off it than tol times its size; if none and
  // not strict, retry with the tolerance multiplied by 10 up to 1 (0.1 for a
  // box tree built from a list of elements). Among the elements of the same
  // dimension, the closest, and among those as close the first one inserted.
  MElement *find(double x, double y, double z, int dim = -1,
                 bool strict = false, double tol = -1.) const;
  // Same, for all the elements, by increasing dimension and in insertion
  // order.
  std::vector<MElement *> findAll(double x, double y, double z, int dim,
                                  bool strict = false, double tol = -1.) const;
  // The element of dimension dim closest to the point, no farther than the
  // distance: for a curve or a surface in space, which a point read from the
  // picture is off by the depth a pixel spans, the one it projects into
  // nearest to it; nullptr if none.
  MElement *findClosest(double x, double y, double z, int dim,
                        double distance) const;
};
#endif
