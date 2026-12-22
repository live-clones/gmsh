// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef BOXTREE_H
#define BOXTREE_H

#include <vector>

// Search structure for the elements near a point: a bounding volume
// hierarchy over the elements' bounding boxes, which the callback gives,
// concurrently for all the elements when the tree is built (it must be
// thread-safe). Elements are opaque pointers: the caller tests the ones it
// gets back. Queries do not modify the tree and can run concurrently once it
// is built.
class BoxTree;

BoxTree *BoxTree_Create(void (*BB)(void *, double *, double *));

void BoxTree_Delete(BoxTree *);

// Add an element; the tree is built by BoxTree_Arrange, once all the elements
// have been inserted.
void BoxTree_Insert(void *, BoxTree *);
void BoxTree_Arrange(BoxTree *);

// Append all the elements whose bounding box, enlarged on each side by
// relTol times its largest extent plus the distance d, contains the point, in
// insertion order.
void BoxTree_SearchAllNear(double *, BoxTree *, double relTol, double d,
                           std::vector<void *> *);

#endif
