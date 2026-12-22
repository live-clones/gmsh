// Gmsh Discrete CAD Modeler - Copyright (C) 2026 C. Geuzaine and J.-F. Remacle
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#ifndef DISCRETE_CAD_MODELER_H
#define DISCRETE_CAD_MODELER_H

#include <array>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "DiscreteCADRecognition.h"

class GModel;

// The internal data of the discrete CAD modeler: points, polylines and
// triangulations, copied into the model as discrete vertices, curves,
// surfaces and volumes by synchronize(). The nodes are shared: the
// triangulations of two surfaces with a common curve use the nodes of its
// polyline. The modeler gives the parameters of the nodes of its surfaces:
// coordinates in their plane, stereographic projections of the two halves of
// a sphere, conformal maps of lateral surfaces and of the two halves of a
// torus onto annuli.
class DiscreteCAD_Internals {
public:
  struct Vertex {
    int node;
  };
  // an open polyline from the node of vertex v0 to the node of vertex v1
  struct Curve {
    int v0, v1;
    std::vector<int> nodes;
  };
  // a triangulation (oriented outwards for the surfaces of a volume) bounded
  // by loops of curves, a negative tag for a curve used backwards, the
  // vertices inside it, the parameters of the corners of its triangles
  // (computed from the triangulation by synchronize if empty), its seams: the
  // curves used twice in its loops, with the parameters of their nodes on
  // their two sides (the side of the curve used forwards first), the curves
  // inside it (its creases), and, for an analytic surface, the map from its
  // parameters to its points (its exact geometry), or only the surface for a
  // primitive (its geometry stays its triangulation); a raw surface is the
  // triangulation of a piece of a file, as read, without curves (see
  // importTriangulations); a classified one, a face of such triangulations
  // to be recognized, with the angles it was classified with (see classify)
  struct Surface {
    std::vector<int> curves;
    std::vector<std::array<int, 3> > triangles;
    std::vector<int> embeddedVertices;
    std::vector<std::array<std::array<double, 2>, 3> > uv;
    std::map<int, std::array<std::vector<std::array<double, 2> >, 2> > seams;
    std::vector<int> embeddedCurves;
    DiscreteCADAnalyticMap analytic;
    bool raw = false;
    bool classified = false;
    // its geometry is its triangulation, without parameters (see
    // addTriangulation): synchronize gives it to the model as it is, to be
    // meshed by the Frontal-Delaunay algorithm on the triangulation
    // (Mesh.Algorithm 12)
    bool unparametrized = false;
    double angle = 0., curveAngle = 0.;
  };
  // a closed shell of surfaces, a negative tag for a surface used reversed,
  // and the surfaces inside it (the volume on their two sides: a surface of
  // a boolean operation with a surface inside a volume, not splitting it)
  struct Volume {
    std::vector<int> surfaces;
    std::vector<int> embeddedSurfaces;
  };
  // what a step of the import of triangulations did: a few lines, and the
  // things it found or changed, to be shown (points, lines or triangles, by
  // the nodes of the modeler, dim + 1 for each one, with a value for each
  // one: a piece, a volume, a surface)
  struct ReportItem {
    std::string label;
    int dim;
    std::vector<int> nodes;
    std::vector<double> values;
  };
  // how the zipping of the cracks by heal goes as its tolerance grows (of
  // all the pieces together: heal keeps its events for the pieces it closes,
  // and zips the cracks of the others each piece alone): the tolerance used,
  // the one proposed, the largest level of its events; the distances from
  // the nodes of the free edges to the nearest free edge not
  // near them, the number of nodes by half decade b (from 10^(b/2) to
  // 10^((b+1)/2)) from the half decade first; before the zipping, then after
  // each event (by levels: the tolerance from which it is made), the free
  // edges, the open and the closed pieces, the nodes merged and inserted,
  // the merges and insertions refused; the free edges of the input, the
  // nodes merged (lines to the nodes they are merged into), inserted, those
  // whose merge or insertion is refused (lines to the other node, or to the
  // nearest end of the edge) and the triangles of the pieces closed by the
  // zipping, each one with its level as value (infinite for the free edges
  // not zipped within the largest level)
  struct Zip {
    double tolerance = 0., proposed = 0., reach = 0.;
    int first = 0;
    std::vector<int> counts;
    std::vector<double> levels;
    std::vector<int> free, open, closed, merged, inserted, refused;
    std::vector<ReportItem> items;
  };
  // how the faces recognize finds on analytic surfaces change with its
  // tolerance: the tolerance used, the one proposed (0 if none), the precision
  // of the coordinates, the largest distance of the surfaces fitted kept; the
  // distances of the nearest surfaces fitted to the classified faces, the
  // number of faces by half decade b (from 10^(b/2) to 10^((b+1)/2)) from the
  // half decade first; for each classified face, the distances of the plane,
  // sphere, cylinder, cone and torus fitted to it (by type, 1 to 5: see
  // simplestSurface), the rounding of its coordinates, and its triangles (an
  // item, the face of each one as value)
  struct Fit {
    double tolerance = 0., proposed = 0., precision = 0., reach = 0.;
    int first = 0;
    std::vector<int> counts;
    std::vector<std::array<double, 6> > deviations;
    std::vector<double> rounding;
    ReportItem faces;
  };
  struct Report {
    std::string text;
    std::vector<ReportItem> items;
    Zip zip;
    Fit fit;
  };
  // an orthonormal frame: origin o and axes e[0], e[1], e[2]
  struct Frame {
    double o[3], e[3][3];
  };

private:
  std::vector<std::array<double, 3> > _nodes;
  std::map<int, Vertex> _vertices;
  std::map<int, Curve> _curves;
  std::map<int, Surface> _surfaces;
  std::map<int, Volume> _volumes;
  int _maxTag[4];
  // entities added since the last synchronize
  bool _changed;
  // the entities copied into the model by the last synchronize
  std::vector<std::pair<int, int> > _synchronized;
  // what the steps of the import of triangulations did, and the topology the
  // last one built
  std::vector<Report> _reports;
  std::string _built;
  bool _exists(int dim, int tag) const;
  // a free tag of dimension dim if tag <= 0, else tag if it is free
  bool _assignTag(int dim, int &tag);
  int _addNode(double x, double y, double z);
  int _addVertex(int node);
  int _addCurve(int v0, int v1, const std::vector<int> &nodes);
  int _addSurface(const std::vector<int> &curves,
                  const std::vector<std::array<int, 3> > &triangles);
  // the n nodes (n even, or 1 for the center) of the ellipse of radii rx, ry
  // in the plane w of frame f, at the angles 2 pi i / n
  std::vector<int> _addRing(const Frame &f, double rx, double ry, double w,
                            int n);
  // the vertices at the angles 0 and pi of a ring, and its two arcs: a from 0
  // to pi, b from pi to 2 pi
  void _addArcs(const std::vector<int> &ring, int &a, int &b);
  // the rings filling the ellipse of radii rx, ry, from its boundary ring
  // inwards, and their triangles, oriented along e[2]
  // the parameters of the corners of the triangles of a surface without seam,
  // from those of their nodes
  void _setUV(int surface,
              const std::function<std::array<double, 2>(int)> &uvOfNode);
  // the parameters of the nodes of a planar surface: their coordinates along
  // the axes eu, ev from o
  void _planarUV(int surface, const double o[3], const double eu[3],
                 const double ev[3]);
  // remove a volume, and its surfaces, curves and vertices that no other
  // entity uses
  void _removeVolume(int tag);
  // the surfaces of an operand of a boolean operation: those of a volume
  // (not those inside it), or a surface (open, it has no inside); false if
  // it is neither
  bool _operandSurfaces(const std::pair<int, int> &dimTag,
                        std::vector<int> &surfaces) const;
  // remove an operand of a boolean operation: a volume (see _removeVolume),
  // or a surface that no volume uses, with its curves and vertices that no
  // other entity uses
  void _removeOperand(const std::pair<int, int> &dimTag);
  // the surfaces, curves and vertices of the triangles of a boolean operation
  // (on the nodes of the modeler), triangle i in the triangle fromTriangle[i]
  // of the surface fromSurface[i] of an operand: the parameters of their
  // corners interpolated in it, the triangles from the same surface connected
  // (those from a surface of alias, its keys, taken as from the surface it
  // gives), their creases along the embedded curves of their surfaces, the
  // exact geometry of their surfaces; the surface of each triangle in
  // surfaceOf
  void _addBooleanTopology(const std::vector<std::array<int, 3> > &triangles,
                           const std::vector<int> &fromSurface,
                           const std::vector<std::size_t> &fromTriangle,
                           const std::map<int, int> *alias,
                           std::vector<int> &surfaceOf);
  // the entities dimTags with their boundaries, by dimension, in entities,
  // with copies on new nodes of those that other entities use (of all of
  // them if all) in their place: the copy of each such entity in copyOf; the
  // nodes they use, used by no other entity, in nodes
  bool _detach(const std::vector<std::pair<int, int> > &dimTags, bool all,
               std::set<int> entities[4], std::map<int, int> copyOf[4],
               std::set<int> &nodes);
  // remove the curves and vertices that no surface uses
  void _removeUnused();
  std::vector<std::array<int, 3> > _fillEllipse(const Frame &f, double rx,
                                                double ry, double w,
                                                const std::vector<int> &ring);
  // the surfaces, curves and vertices of a triangulation of nodes: a surface
  // for each set of triangles of the same label connected across edges of
  // two triangles, curves along the other edges (between two surfaces, of one
  // triangle or of more than two) and along the seams of the surfaces (where
  // the parameters of the corners of their triangles jump, for those with
  // hasUV) and along the creases inside the surfaces (embedded curves), split
  // where more or less than two of them meet, where their kind changes and
  // where they turn by more than curveAngle and at the nodes of ends, the
  // closed ones without such a node in two arcs; the
  // parameters made continuous across the seams of the surfaces that do not
  // go around them. The surface of each triangle in surfaceOf.
  void _addTopology(const std::vector<std::array<int, 3> > &triangles,
                    const std::vector<int> &label,
                    std::vector<std::array<std::array<double, 2>, 3> > &uv,
                    const std::vector<char> &hasUV,
                    const std::set<std::pair<int, int> > &creases,
                    double curveAngle, std::vector<int> &surfaceOf,
                    const std::set<int> *ends = nullptr);
  // the volumes bounded by the surfaces of a triangulation (the surface of
  // each triangle in surfaceOf): the cells of space between them, found by
  // turning around their edges; those of a connected piece of the
  // triangulation inside no cell of another one are volumes, those of a piece
  // inside a cell are volumes if its triangles point out of it, holes if they
  // point into it, and the shell around the piece bounds the cell. For each
  // volume its shells of signed surfaces (negative for a surface oriented
  // inwards), the outer one first; in embedded, if given, the surfaces with
  // the volume on their two sides (ignored otherwise, with a warning).
  std::vector<std::vector<std::vector<int> > >
  _cells(const std::vector<std::array<int, 3> > &triangles,
         const std::vector<int> &surfaceOf,
         std::vector<std::vector<int> > *embedded = nullptr) const;
  // the triangles of a triangulation (3 coordinates per node, 3 node indices
  // from 0 per triangle) on the nodes of the modeler, those at the same
  // coordinates merged, and the piece of each one (0 if pieces is empty)
  bool _mergeNodes(const std::vector<double> &coord,
                   const std::vector<std::size_t> &triangles,
                   const std::vector<int> &pieces,
                   std::vector<std::array<int, 3> > &tri,
                   std::vector<int> &piece, std::vector<int> *nodeOfIndex = nullptr,
                   bool preserveNodeIds = false);
  // the degenerate triangles and the copies removed, the others oriented as
  // their neighbors across the edges of two triangles, as heal does (see
  // removeBadTriangles and orientAsNeighbors)
  bool _cleanTriangles(std::vector<std::array<int, 3> > &tri,
                       std::vector<int> &piece);
  // the patches of a triangulation (the label of each triangle): the
  // triangles of the same piece connected across edges of two triangles that
  // are not sharp (see addTriangulation), and the edges between them in
  // barrier (the sharp ones, and those between two pieces)
  void _patches(const std::vector<std::array<int, 3> > &tri,
                const std::vector<int> &piece, double angle,
                std::vector<int> &label,
                std::set<std::pair<int, int> > &barrier,
                const std::set<std::pair<int, int> > *features = nullptr);
  // the surfaces, curves, vertices and volumes of a triangulation split into
  // patches (the label of each triangle) along the edges of barrier: if
  // recognize, its patches on analytic surfaces within tolerance, and its
  // smooth patches split into their pieces on such surfaces (see
  // addTriangulation), with the maps of the analytic surfaces; the others
  // (all of them if not recognize, then classified surfaces) split into
  // pieces that a map can parametrize (the parameters of the triangles of a
  // label in charts, in their order, kept if they are left as one surface),
  // their topology (see _addTopology), its volumes (see _cells). The volumes
  // and the surfaces bounding none in outDimTags.
  bool _build(std::vector<std::array<int, 3> > &tri, std::vector<int> &label,
              const std::set<std::pair<int, int> > &barrier, double angle,
              double curveAngle, double tolerance, bool recognize,
              std::vector<std::pair<int, int> > &outDimTags,
              Fit *fit = nullptr,
              const std::map<int, std::vector<std::array<std::array<double, 2>,
                                                         3> > > *charts =
                nullptr,
              bool parametrize = true, const std::set<int> *ends = nullptr);
  // the triangles of the surfaces of a mesh file, each surface a piece (see
  // importShapes)
  bool _readTriangulations(const std::string &fileName,
                           std::vector<double> &coord,
                           std::vector<std::size_t> &triangles,
                           std::vector<int> &pieces);
  // the fillets of a volume along the curves of radiusOf (see fillet)
  bool _filletVolume(int volume, const std::map<int, double> &radiusOf,
                     bool removeVolume,
                     std::vector<std::pair<int, int> > &outDimTags);

public:
  DiscreteCAD_Internals();
  void reset();
  bool getChanged() const { return _changed; }
  // what the steps of the import of triangulations did (importShapes,
  // importTriangulations, heal, classify, recognize), in the order they were
  // made (for the interfaces), and the nodes their items are on
  const std::vector<Report> &getReports() const { return _reports; }
  const std::vector<std::array<double, 3> > &getNodes() const { return _nodes; }
  // a box with a corner at (x, y, z) and extents dx, dy, dz; tag is the tag
  // of the volume (a new one if tag <= 0)
  bool addBox(int &tag, double x, double y, double z, double dx, double dy,
              double dz);
  // a sphere whose triangulation is at most tolerance away from the exact
  // surface (Geometry.DiscreteTolerance times the radius if tolerance <= 0)
  bool addSphere(int &tag, double xc, double yc, double zc, double radius,
                 double tolerance);
  // a rectangle in the plane z with a corner at (x, y, z) and extents dx, dy;
  // tag is the tag of the surface
  bool addRectangle(int &tag, double x, double y, double z, double dx,
                    double dy);
  // a disk (an ellipse of radii rx along xAxis, ry, normal to zAxis; the x
  // and z axes if empty), its boundary at most tolerance away from the exact
  // ellipse; tag is the tag of the surface
  bool addDisk(int &tag, double xc, double yc, double zc, double rx, double ry,
               const std::vector<double> &zAxis,
               const std::vector<double> &xAxis, double tolerance);
  // a cylinder of axis (dx, dy, dz) from (x, y, z) and radius r
  bool addCylinder(int &tag, double x, double y, double z, double dx,
                   double dy, double dz, double r, double tolerance);
  // a cone of axis (dx, dy, dz) from (x, y, z), radius r1 at (x, y, z) and r2
  // at the other end (one of them can be zero)
  bool addCone(int &tag, double x, double y, double z, double dx, double dy,
               double dz, double r1, double r2, double tolerance);
  // a torus of center (x, y, z) and axis zAxis (z if empty), radius r1 of its
  // center circle and r2 of its section
  bool addTorus(int &tag, double x, double y, double z, double r1, double r2,
                const std::vector<double> &zAxis, double tolerance);
  // the boolean operation op (0: union, 1: intersection, 2: difference) of
  // the volumes objectDimTags and toolDimTags, exact on their
  // triangulations: the resulting volumes in outDimTags (the first one with
  // the tag tag if positive), and
  // those coming from each input entity in outDimTagsMap; the surfaces of the
  // result keep the parameters of those they come from. The nodes of the
  // result closer than merge times its size are merged; the triangles coming
  // from a surface of alias (its keys) are part of the surfaces of those of
  // the surface it gives.
  bool booleanOperation(
    int op, const std::vector<std::pair<int, int> > &objectDimTags,
    const std::vector<std::pair<int, int> > &toolDimTags,
    std::vector<std::pair<int, int> > &outDimTags,
    std::vector<std::vector<std::pair<int, int> > > &outDimTagsMap, int tag,
    bool removeObject, bool removeTool, double merge = 1.e-12,
    const std::map<int, int> *alias = nullptr);
  // the boolean fragments of the volumes objectDimTags and toolDimTags, all
  // of them split by each other: the pieces of space inside at least one of
  // them, between their surfaces, the volumes in contact sharing the surfaces
  // between them, in outDimTags (the first one with the tag tag if positive,
  // the others with the tag of the only removed volume they are in, if it is
  // free), and those in each input volume in outDimTagsMap (see
  // booleanOperation)
  bool booleanFragments(
    const std::vector<std::pair<int, int> > &objectDimTags,
    const std::vector<std::pair<int, int> > &toolDimTags,
    std::vector<std::pair<int, int> > &outDimTags,
    std::vector<std::vector<std::pair<int, int> > > &outDimTagsMap, int tag,
    bool removeObject, bool removeTool, double merge = 1.e-12);
  // the entities dimTags, with their boundaries, transformed by the affine
  // map x -> A x + b, matrix the rows of [A b] (12 values, or 16 for a 4x4
  // matrix whose last row is ignored); the entities of their boundaries that
  // other entities use are copied, the copies transformed. The analytic
  // surfaces stay exact under the similarities (rigid motions, symmetries,
  // uniform dilations), and become their triangulations under the other maps
  bool affineTransform(const std::vector<std::pair<int, int> > &dimTags,
                       const std::vector<double> &matrix);
  bool translate(const std::vector<std::pair<int, int> > &dimTags, double dx,
                 double dy, double dz);
  // the rotation of angle around the axis (ax, ay, az) through (x, y, z)
  bool rotate(const std::vector<std::pair<int, int> > &dimTags, double x,
              double y, double z, double ax, double ay, double az,
              double angle);
  // the dilation of factors a, b, c along x, y, z from (x, y, z)
  bool dilate(const std::vector<std::pair<int, int> > &dimTags, double x,
              double y, double z, double a, double b, double c);
  // the symmetry with respect to the plane a x + b y + c z + d = 0
  bool symmetry(const std::vector<std::pair<int, int> > &dimTags, double a,
                double b, double c, double d);
  // copies of the entities dimTags, with their boundaries, in outDimTags
  bool copy(const std::vector<std::pair<int, int> > &dimTags,
            std::vector<std::pair<int, int> > &outDimTags);
  // remove the entities dimTags (not those that entities left use), and, if
  // recursive, the entities of their boundaries that no other entity uses
  void remove(const std::vector<std::pair<int, int> > &dimTags,
              bool recursive = false);
  // the volumes volumeTags filleted along the curves curveTags (and the
  // curves continuing them tangentially) with the radii (one, or one for each
  // curve): the ball of radius r rolling on the two surfaces of each curve
  // removes the solid between it and the curve if it is convex, fills the
  // space between them if it is concave; three fillets of the same radius
  // and kind meeting at a vertex are joined by the part of the ball touching
  // their three surfaces. The resulting volumes in outDimTags.
  bool fillet(const std::vector<int> &volumeTags,
              const std::vector<int> &curveTags,
              const std::vector<double> &radii,
              std::vector<std::pair<int, int> > &outDimTags, bool removeVolume);
  // a triangulation (3 coordinates per node, 3 node indices from 0 per
  // triangle, and for each triangle the piece of the input it belongs to, if
  // not empty) and its topology: its surfaces, the triangles connected across
  // edges of two triangles whose normals make an angle smaller than angle (in
  // the same piece), the curves between them, along its boundaries and its
  // non-manifold edges (not the sharp edges inside a surface), split where
  // they turn by more than curveAngle, and its volumes, the cells of space
  // they bound (see _cells), every surface
  // oriented outwards of the first volume whose outer shell it is on, or else
  // of the first volume it bounds. The surfaces whose nodes are at most
  // tolerance away from a plane, a sphere, a cylinder, a cone or a torus
  // (Geometry.DiscreteTolerance times the size of the triangulation if
  // tolerance <= 0) get the parameters of the primitives (see
  // analyticParameters), the others are split into their pieces on such
  // surfaces up to the precision of the coordinates (see segmentSurface), the
  // rest parametrized as they are, cut open into a disk along seams if they
  // are not one. The volumes and the surfaces bounding none in outDimTags.
  // Without parametrize, no analytic surface is recognized and no parameter
  // computed: the surfaces are their triangulations (see
  // Surface::unparametrized). The edges of features (pairs of node indices)
  // are sharp whatever angle: curves, between two surfaces where they split
  // a piece, embedded in it where they do not. The nodes of ends (indices)
  // end the curves through them whatever angle: vertices.
  // With preserveNodeIds, coincident nodes with different input indices
  // stay separate, e.g. two independent sheets touching at a single point.
  bool addTriangulation(const std::vector<double> &coord,
                        const std::vector<std::size_t> &triangles,
                        const std::vector<int> &pieces, double angle,
                        double curveAngle, double tolerance,
                        std::vector<std::pair<int, int> > &outDimTags,
                        bool parametrize = true,
                        const std::vector<std::size_t> *features = nullptr,
                        const std::vector<std::size_t> *ends = nullptr,
                        bool preserveNodeIds = false);
  // the triangulations of the surfaces of a mesh file (STL, MSH, OBJ, PLY,
  // OFF, VTK, MESH), each surface of the file a piece, and their topology
  // (see addTriangulation)
  bool importShapes(const std::string &fileName, double angle,
                    double curveAngle, double tolerance,
                    std::vector<std::pair<int, int> > &outDimTags);
  // the steps of importShapes, one at a time: the triangulations of the
  // surfaces of a mesh file as read, a raw surface for each one, without
  // curves (their nodes at the same coordinates merged), in outDimTags
  bool importTriangulations(const std::string &fileName,
                            std::vector<std::pair<int, int> > &outDimTags);
  // the raw surfaces surfaceTags (all of them if empty) healed together:
  // their degenerate triangles and their copies removed, their triangles
  // oriented, the open pieces bounding volumes found by the winding number
  // (see DiscreteCADHeal.h), the pieces closed within tolerance by the
  // zipping of their cracks (the nodes of their free edges merged, inserted
  // into the free edges they are on; the tolerance proposed by zipTolerance
  // if it is not positive), the others left as they are
  bool heal(const std::vector<int> &surfaceTags, double tolerance);
  // the raw surfaces surfaceTags (all of them if empty) replaced by their
  // faces, split where the normals turn by more than angle (each raw surface
  // a piece, see _patches), their curves (split where they turn by more than
  // curveAngle) and the volumes they bound, the faces parametrized as they
  // are (classified surfaces, see recognize). The volumes and the surfaces
  // bounding none in outDimTags
  bool classify(const std::vector<int> &surfaceTags, double angle,
                double curveAngle,
                std::vector<std::pair<int, int> > &outDimTags);
  // the classified surfaces dimTags, and those of the volumes dimTags (all of
  // them if empty), with those they share curves or volumes with, built again
  // as addTriangulation builds them: those within tolerance of a plane, a
  // sphere, a cylinder, a cone or a torus on it (exact: their geometry, and
  // that of the curves where two of them meet, given by the analytic
  // surfaces), the others split into their pieces on such surfaces (faces
  // meeting tangentially); the tags of the volumes, and of the surfaces left
  // whole, kept. The volumes and the surfaces bounding none in outDimTags
  bool recognize(const std::vector<std::pair<int, int> > &dimTags,
                 double tolerance,
                 std::vector<std::pair<int, int> > &outDimTags);
  // the entities copied into the model, replacing those of the previous call
  void synchronize(GModel *model);
};

#endif
