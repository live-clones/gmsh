// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <cstddef>
#include <vector>
#include "GmshMessage.h"
#include "Geo.h"
#include "GeoInterpolation.h"
#include "Numeric.h"
#include "Context.h"

static double const fd_eps = 1.0e-8;
static double const inv_fd_eps = 1.0/1.0e-8;

// the control point i of a curve, i being in range
static inline Vertex *ControlPoint(List_T *l, int i)
{
  return *(Vertex **)List_Pointer_Fast(l, i);
}

static void InterpolateCatmullRom(Vertex *v[4], double t, Vertex &V)
{
  V.lc = (1 - t) * v[1]->lc + t * v[2]->lc;
  V.w = (1 - t) * v[1]->w + t * v[2]->w;
  const double t2 = t * t;
  const double t3 = t * t * t;
  const double s[4] = {-.5 * t3 + t2 - .5 * t, 1.5 * t3 - 2.5 * t2 + 1,
                       -1.5 * t3 + 2 * t2 + .5 * t, 0.5 * t3 - 0.5 * t2};
  V.Pos.X = s[0] * v[0]->Pos.X + s[1] * v[1]->Pos.X + s[2] * v[2]->Pos.X +
            s[3] * v[3]->Pos.X;
  V.Pos.Y = s[0] * v[0]->Pos.Y + s[1] * v[1]->Pos.Y + s[2] * v[2]->Pos.Y +
            s[3] * v[3]->Pos.Y;
  V.Pos.Z = s[0] * v[0]->Pos.Z + s[1] * v[1]->Pos.Z + s[2] * v[2]->Pos.Z +
            s[3] * v[3]->Pos.Z;
}

static Vertex InterpolateCubicSpline(Vertex *v[4], double t, double mat[4][4],
                                     double t1, double t2)
{
  const double px[4] = {v[0]->Pos.X, v[1]->Pos.X, v[2]->Pos.X, v[3]->Pos.X};
  const double py[4] = {v[0]->Pos.Y, v[1]->Pos.Y, v[2]->Pos.Y, v[3]->Pos.Y};
  const double pz[4] = {v[0]->Pos.Z, v[1]->Pos.Z, v[2]->Pos.Z, v[3]->Pos.Z};
  double cx[4] = {0., 0., 0., 0.};
  double cy[4] = {0., 0., 0., 0.};
  double cz[4] = {0., 0., 0., 0.};

  for(int j = 0; j < 4; j++) {
    for(int i = 0; i < 4; i++) {
      const double m = mat[i][j];
      cx[i] += m * px[j];
      cy[i] += m * py[j];
      cz[i] += m * pz[j];
    }
  }

  const double T[4] = {t * t * t, t * t, t, 1.};
  double x = 0., y = 0., z = 0.;
  for(int j = 0; j < 4; j++) {
    x += T[j] * cx[j];
    y += T[j] * cy[j];
    z += T[j] * cz[j];
  }

  Vertex V;
  V.Pos.X = x;
  V.Pos.Y = y;
  V.Pos.Z = z;
  V.lc = (1 - t) * v[1]->lc + t * v[2]->lc;
  V.w = (1 - t) * v[1]->w + t * v[2]->w;
  return V;
}

static inline void InterpolateCubicSplineGeometryCoords(Vertex *v[4],
                                                        double mat[4][4],
                                                        SPoint2 coord[4])
{
  const double qx[4] = {v[0]->pntOnGeometry.x(), v[1]->pntOnGeometry.x(),
                        v[2]->pntOnGeometry.x(), v[3]->pntOnGeometry.x()};
  const double qy[4] = {v[0]->pntOnGeometry.y(), v[1]->pntOnGeometry.y(),
                        v[2]->pntOnGeometry.y(), v[3]->pntOnGeometry.y()};
  double cx[4] = {0., 0., 0., 0.};
  double cy[4] = {0., 0., 0., 0.};

  for(int j = 0; j < 4; j++) {
    for(int i = 0; i < 4; i++) {
      const double m = mat[i][j];
      const double dx = qx[j] * m;
      const double dy = qy[j] * m;
      cx[i] += dx;
      cy[i] += dy;
    }
  }
  for(int i = 0; i < 4; i++) coord[i].setPosition(cx[i], cy[i]);
}

static inline SPoint2 InterpolateCubicSplineT(const SPoint2 coord[4], double t)
{
  const double T[4] = {t * t * t, t * t, t, 1.};
  double x = 0., y = 0.;
  for(int j = 0; j < 4; j++) {
    const double dx = coord[j].x() * T[j];
    const double dy = coord[j].y() * T[j];
    x += dx;
    y += dy;
  }
  return SPoint2(x, y);
}

struct UBSGeometrySegment {
  double t1, t2;
  SPoint2 coord[4];
};

static bool prepareUBSGeometrySegment(Curve *c, const double *pars, int n,
                                      UBSGeometrySegment &seg)
{
  if(c->Num < 0 || c->Typ != MSH_SEGM_BSPLN || !c->geometry) return false;
  bool periodic = (c->end == c->beg);
  int NbControlPoints = List_Nbr(c->Control_Points);
  int NbCurves = NbControlPoints + (periodic ? -1 : 1);
  if(NbControlPoints <= 0 || NbCurves <= 0) return false;
  double firstScaled = pars[0] * (double)NbCurves;
  int iCurve = (int)firstScaled;
  if(firstScaled < (double)iCurve) iCurve -= 1;
  if(iCurve == NbCurves) iCurve -= 1;
  if(iCurve < 0 || iCurve >= NbCurves) return false;
  for(int i = 1; i < n; i++) {
    double scaled = pars[i] * (double)NbCurves;
    int j = (int)scaled;
    if(scaled < (double)j) j -= 1;
    if(j == NbCurves) j -= 1;
    if(j != iCurve) return false;
  }
  Vertex *v[4];
  for(int i = 0; i < 4; i++) {
    int k;
    if(periodic) {
      k = (iCurve - 1 + i) % (NbControlPoints - 1);
      if(k < 0) k += NbControlPoints - 1;
    }
    else {
      k = std::max(0, std::min(iCurve - 2 + i, NbControlPoints - 1));
    }
    v[i] = ControlPoint(c->Control_Points, k);
  }
  double InvNbCurves = 1.0 / (double)(NbCurves);
  seg.t1 = (double)(iCurve) * InvNbCurves;
  seg.t2 = (double)(iCurve + 1) * InvNbCurves;
  InterpolateCubicSplineGeometryCoords(v, c->mat, seg.coord);
  return true;
}

static SPoint2 evalUBSGeometrySegment(const UBSGeometrySegment &seg, double u)
{
  double t = (u - seg.t1) / (seg.t2 - seg.t1);
  const double T[4] = {t * t * t, t * t, t, 1.};
  double x = 0., y = 0.;
  for(int j = 0; j < 4; j++) {
    const double dx = seg.coord[j].x() * T[j];
    const double dy = seg.coord[j].y() * T[j];
    x += dx;
    y += dy;
  }
  return SPoint2(x, y);
}

static void evalUBSGeometryPoint(gmshSurface *s, const UBSGeometrySegment &seg,
                                 double u, Coord &pos)
{
  SPoint2 p = evalUBSGeometrySegment(seg, u);
  SPoint3 pt = s->point(p.x(), p.y());
  pos.X = pt.x();
  pos.Y = pt.y();
  pos.Z = pt.z();
}

static void firstDerEps(double u, double &eps1, double &eps2)
{
  eps1 = (u < fd_eps) ? 0.0 : fd_eps;
  eps2 = (u > 1 - fd_eps) ? 0.0 : fd_eps;
}

static bool InterpolateUBSGeometryFirstDer(Curve *c, double u, Vertex &D)
{
  if(!c || !c->geometry) return false;
  double eps1, eps2;
  firstDerEps(u, eps1, eps2);
  const double pars[2] = {u - eps1, u + eps2};
  UBSGeometrySegment seg;
  if(!prepareUBSGeometrySegment(c, pars, 2, seg)) return false;
  Coord pos[2];
  evalUBSGeometryPoint(c->geometry, seg, pars[0], pos[0]);
  evalUBSGeometryPoint(c->geometry, seg, pars[1], pos[1]);
  D = Vertex();
  const double inv_eps12 = 1.0 / (eps1 + eps2);
  D.Pos.X = (pos[1].X - pos[0].X) * inv_eps12;
  D.Pos.Y = (pos[1].Y - pos[0].Y) * inv_eps12;
  D.Pos.Z = (pos[1].Z - pos[0].Z) * inv_eps12;
  D.u = u;
  return true;
}

bool InterpolateCurvePointFirstDer(Curve *c, double u, Vertex &V, Vertex &D)
{
  if(!c || !c->geometry) return false;
  double eps1, eps2;
  firstDerEps(u, eps1, eps2);
  const double pars[3] = {u, u - eps1, u + eps2};
  UBSGeometrySegment seg;
  if(!prepareUBSGeometrySegment(c, pars, 3, seg)) return false;
  Coord pos[3];
  for(int i = 0; i < 3; i++)
    evalUBSGeometryPoint(c->geometry, seg, pars[i], pos[i]);
  V = Vertex();
  V.Pos = pos[0];
  V.u = u;
  D = Vertex();
  const double inv_eps12 = 1.0 / (eps1 + eps2);
  D.Pos.X = (pos[2].X - pos[1].X) * inv_eps12;
  D.Pos.Y = (pos[2].Y - pos[1].Y) * inv_eps12;
  D.Pos.Z = (pos[2].Z - pos[1].Z) * inv_eps12;
  D.u = u;
  return true;
}

// interpolation in the parametric space
SPoint2 InterpolateCubicSpline(Vertex *v[4], double t, double mat[4][4],
                               double t1, double t2, gmshSurface *s)
{
  SPoint2 coord[4];
  InterpolateCubicSplineGeometryCoords(v, mat, coord);
  return InterpolateCubicSplineT(coord, t);
}

void UpdateCurveGeometryCache(Curve *c)
{
  c->splineGeometryCoords.clear();
  if(!c->geometry) return;
  if(c->Typ == MSH_SEGM_BSPLN) {
    int NbControlPoints = List_Nbr(c->Control_Points);
    bool periodic = (c->end == c->beg);
    if(NbControlPoints < (periodic ? 2 : 1)) return;
    int NbCurves = NbControlPoints + (periodic ? -1 : 1);
    c->splineGeometryCoords.resize((std::size_t)NbCurves * 4);
    for(int iCurve = 0; iCurve < NbCurves; iCurve++) {
      Vertex *v[4];
      for(int i = 0; i < 4; i++) {
        int k;
        if(periodic) {
          k = (iCurve - 1 + i) % (NbControlPoints - 1);
          if(k < 0) k += NbControlPoints - 1;
        }
        else {
          k = std::max(0, std::min(iCurve - 2 + i, NbControlPoints - 1));
        }
        v[i] = ControlPoint(c->Control_Points, k);
      }
      SPoint2 coord[4];
      InterpolateCubicSplineGeometryCoords(v, c->mat, coord);
      for(int i = 0; i < 4; i++)
        c->splineGeometryCoords[(std::size_t)iCurve * 4 + i] = coord[i];
    }
  }
  else if(c->Typ == MSH_SEGM_SPLN) {
    int N = List_Nbr(c->Control_Points);
    if(N < 2) return;
    bool periodic = (c->end == c->beg);
    int NbCurves = N - 1;
    c->splineGeometryCoords.resize((std::size_t)NbCurves * 4);
    for(int iCurve = 0; iCurve < NbCurves; iCurve++) {
      Vertex temp1, temp2;
      Vertex *v[4];
      v[1] = ControlPoint(c->Control_Points, iCurve);
      v[2] = ControlPoint(c->Control_Points, iCurve + 1);
      if(!iCurve) {
        if(periodic) { v[0] = ControlPoint(c->Control_Points, N - 2); }
        else {
          v[0] = &temp1;
          v[0]->pntOnGeometry = v[1]->pntOnGeometry * 2. - v[2]->pntOnGeometry;
        }
      }
      else {
        v[0] = ControlPoint(c->Control_Points, iCurve - 1);
      }
      if(iCurve == N - 2) {
        if(periodic) { v[3] = ControlPoint(c->Control_Points, 1); }
        else {
          v[3] = &temp2;
          v[3]->pntOnGeometry = v[2]->pntOnGeometry * 2. - v[1]->pntOnGeometry;
        }
      }
      else {
        v[3] = ControlPoint(c->Control_Points, iCurve + 2);
      }
      SPoint2 coord[4];
      InterpolateCubicSplineGeometryCoords(v, c->mat, coord);
      for(int i = 0; i < 4; i++)
        c->splineGeometryCoords[(std::size_t)iCurve * 4 + i] = coord[i];
    }
  }
}

static Vertex InterpolateBezier(Curve *Curve, double u)
{
  int NbControls = List_Nbr(Curve->Control_Points);
  if(NbControls < 1) return Vertex();

  std::vector<Coord> controls(NbControls);

  if(Curve->geometry) {
    for(int i = 0; i < NbControls; ++i) {
      Vertex *v = ControlPoint(Curve->Control_Points, i);
      controls[i] = {v->pntOnGeometry.x(), v->pntOnGeometry.y(), 0};
    }
  }
  else {
    for(int i = 0; i < NbControls; ++i) {
      controls[i] = ControlPoint(Curve->Control_Points, i)->Pos;
    }
  }

  // De Casteljau's algorithm:
  while(NbControls > 1) {
    NbControls--;
    for(int i = 0; i < NbControls; ++i) {
      Coord c1 = controls[i];
      Coord c2 = controls[i + 1];
      c2.X = (1 - u) * c1.X + u * c2.X;
      c2.Y = (1 - u) * c1.Y + u * c2.Y;
      c2.Z = (1 - u) * c1.Z + u * c2.Z;
      controls[i] = c2;
    }
  }

  Coord c = controls[0];

  if(Curve->geometry) {
    SPoint3 pt = Curve->geometry->point(c.X, c.Y);
    Vertex V;
    V.Pos.X = pt.x();
    V.Pos.Y = pt.y();
    V.Pos.Z = pt.z();
    return V;
  }
  else {
    Vertex V;
    V.Pos.X = c.X;
    V.Pos.Y = c.Y;
    V.Pos.Z = c.Z;
    return V;
  }
}

// Uniform BSplines
static void InterpolateUBS(Curve *Curve, double u, Vertex &V)
{
  if(Curve->geometry) {
    gmshSurface *geometry = Curve->geometry;
    List_T *controls = Curve->Control_Points;
    bool periodic = (Curve->end == Curve->beg);
    int NbControlPoints = List_Nbr(controls);
    if(NbControlPoints < 1 || (periodic && NbControlPoints < 2)) return;
    int NbCurves = NbControlPoints + (periodic ? -1 : 1);
    double uNbCurves = u * (double)NbCurves;
    int iCurve = (int)uNbCurves;
    if(uNbCurves < (double)iCurve) iCurve -= 1;
    if(iCurve == NbCurves) iCurve -= 1; // u = 1
    double InvNbCurves = 1.0 / (double)(NbCurves);
    double t1 = (double)(iCurve) * InvNbCurves;
    double t2 = (double)(iCurve + 1) * InvNbCurves;
    double t = (u - t1) / (t2 - t1);
    const std::vector<SPoint2> &coords = Curve->splineGeometryCoords;
    if(iCurve >= 0 && iCurve < NbCurves &&
       coords.size() == (std::size_t)NbCurves * 4) {
      SPoint2 pp =
        InterpolateCubicSplineT(&coords[(std::size_t)iCurve * 4], t);
      SPoint3 pt = geometry->point(pp.x(), pp.y());
      V.Pos.X = pt.x();
      V.Pos.Y = pt.y();
      V.Pos.Z = pt.z();
      return;
    }
    Vertex *v[4];
    if(periodic) {
      const int M = NbControlPoints - 1;
      int k = iCurve - 1;
      if(k < 0) {
        k %= M;
        if(k < 0) k += M;
      }
      else if(k >= M) {
        k %= M;
      }
      for(int i = 0; i < 4; i++) {
        v[i] = ControlPoint(controls, k);
        if(++k == M) k = 0;
      }
    }
    else {
      for(int i = 0; i < 4; i++) {
        int k = std::max(0, std::min(iCurve - 2 + i, NbControlPoints - 1));
        v[i] = ControlPoint(controls, k);
      }
    }
    SPoint2 pp = InterpolateCubicSpline(v, t, Curve->mat, t1, t2, geometry);
    SPoint3 pt = geometry->point(pp.x(), pp.y());
    V.Pos.X = pt.x();
    V.Pos.Y = pt.y();
    V.Pos.Z = pt.z();
    return;
  }

  // Mat for 2 control points (=> linear)
  static double mat2[4][4] = {
    {0, 0, 0, 0}, {0, 0, 0, 0}, {-1, 1, 0, 0}, {1, 0, 0, 0}};
  // Mat for 3 control points (=> quadratic, Bézier)
  static double mat3[4][4] = {
    {0, 0, 0, 0}, {1, -2, 1, 0}, {-2, 2, 0, 0}, {1, 0, 0, 0}};
  // Mat for 4 control points (=> cubic, Bézier)
  static double mat4[4][4] = {{-1, 3, -3, 1}, // t^3
                              {3, -6, 3, 0}, // t^2
                              {-3, 3, 0, 0}, // t^1
                              {1, 0, 0, 0}}; // t^0
  // n0  n1  n2  n3
  // Mat for 5 control points (left extremity, other obtained by symmetry)
  static double mat5[4][4] = {
    {-1, 7. / 4, -1, 1. / 4}, {3, -4.5, 1.5, 0}, {-3, 3, 0, 0}, {1, 0, 0, 0}};
  // Mat for 6 control points (left extremity + middle, right obtained by
  // symmetry)
  static double mat6_1[4][4] = {{-1, 7. / 4, -11. / 12, 2. / 12},
                                {3, -4.5, 1.5, 0},
                                {-3, 3, 0, 0},
                                {1, 0, 0, 0}};
  static double mat6_2[4][4] = {{-1. / 4, 7. / 12, -7. / 12, 1. / 4},
                                {3. / 4, -5. / 4, 1. / 2, 0},
                                {-3. / 4, 1. / 4, 1. / 2, 0},
                                {1. / 4, 7. / 12, 1. / 6, 0}};
  // Mat for 7+ control points
  static double matext_1[4][4] = {{-1, 7. / 4, -11. / 12, 1. / 6},
                                  {3, -4.5, 1.5, 0},
                                  {-3, 3, 0, 0},
                                  {1, 0, 0, 0}};
  static double mat7_2[4][4] = {{-1. / 4, 7. / 12, -1. / 2, 1. / 6},
                                {3. / 4, -5. / 4, 1. / 2, 0},
                                {-3. / 4, 1. / 4, 1. / 2, 0},
                                {1. / 4, 7. / 12, 1. / 6, 0}};
  static double matext_2[4][4] = {{-1. / 4, 7. / 12, -.5, 1. / 6},
                                  {3. / 4, -5. / 4, .5, 0},
                                  {-3. / 4, 1. / 4, .5, 0},
                                  {1. / 4, 7. / 12, 1. / 6, 0}};

  List_T *controls = Curve->Control_Points;
  bool periodic = (Curve->end == Curve->beg);

  int NbControlPoints = List_Nbr(controls);
  if(NbControlPoints < 1 || (periodic && NbControlPoints < 2)) return;
  int NbCurves = NbControlPoints + (periodic ? -1 : -3);

  NbCurves = std::max(NbCurves, 1);

  double uNbCurves = u * static_cast<double>(NbCurves);
  int iCurve = static_cast<int>(uNbCurves);
  if(uNbCurves < static_cast<double>(iCurve)) iCurve -= 1;
  if(iCurve == NbCurves) iCurve -= 1; // u = 1

  double t1 = static_cast<double>(iCurve) / static_cast<double>(NbCurves);
  double t2 = static_cast<double>(iCurve + 1) / static_cast<double>(NbCurves);
  double t = (u - t1) / (t2 - t1);

  Vertex *v[4];
  if(periodic) {
    const int M = NbControlPoints - 1;
    int k = iCurve - 1;
    if(k < 0) {
      k %= M;
      if(k < 0) k += M;
    }
    else if(k >= M) {
      k %= M;
    }
    for(int i = 0; i < 4; i++) {
      if(k >= 0 && k < NbControlPoints) {
        v[i] = ControlPoint(controls, k);
      }
      else {
        Msg::Warning("Wrong control point index %d in bspline", k);
        return;
      }
      if(++k == M) k = 0;
    }
  }
  else {
    for(int i = 0; i < 4; i++) {
      int k = std::min(iCurve + i, NbControlPoints - 1);
      if(k < 0) k = 0;
      if(k >= 0 && k < NbControlPoints) {
        v[i] = ControlPoint(controls, k);
      }
      else {
        Msg::Warning("Wrong control point index %d in bspline", k);
        return;
      }
    }
  }

  double(*matrix)[4][4] = &Curve->mat;
  if(!periodic) {
    // Inverse if right extremity
    if((NbControlPoints > 6 && iCurve >= NbCurves - 2) ||
       (NbControlPoints > 4 && iCurve == NbCurves - 1)) {
      Vertex *v_tmp = v[0];
      v[0] = v[3];
      v[3] = v_tmp;
      v_tmp = v[1];
      v[1] = v[2];
      v[2] = v_tmp;
      t = 1 - t;
      double t_tmp = t1;
      t1 = t2;
      t2 = t_tmp;
      iCurve = NbCurves - 1 - iCurve;
    }
    if(iCurve == 0) {
      switch(NbControlPoints) {
      case 2: matrix = &mat2; break;
      case 3: matrix = &mat3; break;
      case 4: matrix = &mat4; break;
      case 5: matrix = &mat5; break;
      case 6: matrix = &mat6_1; break;
      default: matrix = &matext_1; break;
      }
    }
    else if(iCurve == 1) {
      switch(NbControlPoints) {
      case 6: matrix = &mat6_2; break;
      case 7: matrix = &mat7_2; break;
      default: matrix = &matext_2; break;
      }
    }
  }

  V = InterpolateCubicSpline(v, t, *matrix, t1, t2);
}

// Non Uniform BSplines
int findSpan(double u, int deg, int n, float *U)
{
  if(u >= U[n]) return n - 1;
  if(u <= U[0]) return deg;

  int low = deg;
  int high = n + 1;
  int mid = (low + high) / 2;

  while(u < U[mid] || u >= U[mid + 1]) {
    if(u < U[mid])
      high = mid;
    else
      low = mid;
    mid = (low + high) / 2;
  }
  return mid;
}

static void basisFuns(double u, int i, int deg, float *U, double *N)
{
  double left[1000];
  double *right = &left[deg + 1];

  double temp, saved;

  N[0] = 1.0;
  for(int j = 1; j <= deg; j++) {
    left[j] = u - U[i + 1 - j];
    right[j] = U[i + j] - u;
    saved = 0.0;
    for(int r = 0; r < j; r++) {
      temp = N[r] / (right[r + 1] + left[j - r]);
      N[r] = saved + right[r + 1] * temp;
      saved = left[j - r] * temp;
    }
    N[j] = saved;
  }
}

static Vertex InterpolateNurbs(Curve *Curve, double u)
{
  double Nb[1000];
  int span =
    findSpan(u, Curve->degre, List_Nbr(Curve->Control_Points), Curve->k);
  basisFuns(u, span, Curve->degre, Curve->k, Nb);
  Vertex p;
  p.Pos.X = p.Pos.Y = p.Pos.Z = p.w = p.lc = 0.0;
  for(int i = Curve->degre; i >= 0; --i) {
    Vertex *v = ControlPoint(Curve->Control_Points, span - Curve->degre + i);
    p.Pos.X += Nb[i] * v->Pos.X;
    p.Pos.Y += Nb[i] * v->Pos.Y;
    p.Pos.Z += Nb[i] * v->Pos.Z;
    p.w += Nb[i] * v->w;
    p.lc += Nb[i] * v->lc;
  }
  return p;
}

static Vertex InterpolateCurvePoint(Curve *c, double u)
{
  Vertex V;
  Vertex *v[5];
  double theta, t1, t2, t;

  switch(c->Typ) {
  case MSH_SEGM_LINE: {
    int N = List_Nbr(c->Control_Points);

    if(N < 2) {
      Msg::Error("Line with less than 2 control points");
      V.Pos.X = V.Pos.Y = V.Pos.Z = 0;
    }
    else {
      int i = static_cast<int>(static_cast<double>(N - 1) * u);
      // clamp
      if(i >= N - 1) i = N - 2;
      if(i < 0) i = 0;

      double inv_N1 = 1.0 / static_cast<double>(N - 1);

      t1 = static_cast<double>(i) * inv_N1;
      t2 = static_cast<double>(i + 1) * inv_N1;
      t = (u - t1) / (t2 - t1);

      v[1] = ControlPoint(c->Control_Points, i);
      v[2] = ControlPoint(c->Control_Points, i + 1);

      if(!c->geometry) {
        V.Pos.X = v[1]->Pos.X + t * (v[2]->Pos.X - v[1]->Pos.X);
        V.Pos.Y = v[1]->Pos.Y + t * (v[2]->Pos.Y - v[1]->Pos.Y);
        V.Pos.Z = v[1]->Pos.Z + t * (v[2]->Pos.Z - v[1]->Pos.Z);
        V.w = (1. - t) * v[1]->w + t * v[2]->w;
        V.lc = (1. - t) * v[1]->lc + t * v[2]->lc;
      }
      else {
        const SPoint2 &p1 = v[1]->pntOnGeometry;
        const SPoint2 &p2 = v[2]->pntOnGeometry;
        const double dx = (p2.x() - p1.x()) * t;
        const double dy = (p2.y() - p1.y()) * t;
        SPoint2 p(p1.x() + dx, p1.y() + dy);
        SPoint3 pp = c->geometry->point(p.x(), p.y());
        V.Pos.X = pp.x();
        V.Pos.Y = pp.y();
        V.Pos.Z = pp.z();
      }
    }
    break;
  }

  case MSH_SEGM_CIRC:
  case MSH_SEGM_CIRC_INV:
  case MSH_SEGM_ELLI:
  case MSH_SEGM_ELLI_INV: {
    int N = List_Nbr(c->Control_Points);
    if(N < 2) {
      Msg::Error("Circle or ellipse with less than 2 control points");
      V.Pos.X = V.Pos.Y = V.Pos.Z = 0;
    }
    else {
      if(c->Typ == MSH_SEGM_CIRC_INV || c->Typ == MSH_SEGM_ELLI_INV) {
        V.u = 1. - u;
        u = V.u;
      }
      theta = c->Circle.t1 - (c->Circle.t1 - c->Circle.t2) * u;
      theta -= c->Circle.incl; // for ellipses

      V.Pos.X = c->Circle.f1 * std::cos(theta) * std::cos(c->Circle.incl) -
                c->Circle.f2 * std::sin(theta) * std::sin(c->Circle.incl);
      V.Pos.Y = c->Circle.f1 * std::cos(theta) * std::sin(c->Circle.incl) +
                c->Circle.f2 * std::sin(theta) * std::cos(c->Circle.incl);
      V.Pos.Z = 0.0;

      Projette(&V, c->Circle.invmat);
      v[0] = ControlPoint(c->Control_Points, 1);

      V.Pos.X += v[0]->Pos.X;
      V.Pos.Y += v[0]->Pos.Y;
      V.Pos.Z += v[0]->Pos.Z;

      V.w = (1. - u) * c->beg->w + u * c->end->w;
      V.lc = (1. - u) * c->beg->lc + u * c->end->lc;
    }
    break;
  }

  case MSH_SEGM_BSPLN: InterpolateUBS(c, u, V); break;

  case MSH_SEGM_BEZIER: V = InterpolateBezier(c, u); break;

  case MSH_SEGM_NURBS: V = InterpolateNurbs(c, u); break;

  case MSH_SEGM_SPLN: {
    int N = List_Nbr(c->Control_Points);
    if(N < 2) {
      Msg::Error("Spline with less than 2 control points");
      V.Pos.X = V.Pos.Y = V.Pos.Z = 0;
    }
    else {
      int i = static_cast<double>(N - 1) * u;

      // clamp
      if(i < 0) i = 0;
      if(i >= N - 1) i = N - 2;

      t1 = static_cast<double>(i) / static_cast<double>(N - 1);
      t2 = static_cast<double>(i + 1) / static_cast<double>(N - 1);
      t = (u - t1) / (t2 - t1);

      if(c->geometry) {
        const std::vector<SPoint2> &coords = c->splineGeometryCoords;
        if(coords.size() == (std::size_t)(N - 1) * 4) {
          SPoint2 pp = InterpolateCubicSplineT(&coords[(std::size_t)i * 4], t);
          SPoint3 pt = c->geometry->point(pp.x(), pp.y());
          V.Pos.X = pt.x();
          V.Pos.Y = pt.y();
          V.Pos.Z = pt.z();
          break;
        }
      }

      Vertex temp1, temp2;
      v[1] = ControlPoint(c->Control_Points, i);
      v[2] = ControlPoint(c->Control_Points, i + 1);
      if(!i) {
        if(c->beg == c->end) { v[0] = ControlPoint(c->Control_Points, N - 2); }
        else {
          v[0] = &temp1;
          v[0]->Pos.X = 2. * v[1]->Pos.X - v[2]->Pos.X;
          v[0]->Pos.Y = 2. * v[1]->Pos.Y - v[2]->Pos.Y;
          v[0]->Pos.Z = 2. * v[1]->Pos.Z - v[2]->Pos.Z;
          v[0]->pntOnGeometry = v[1]->pntOnGeometry * 2. - v[2]->pntOnGeometry;
        }
      }
      else {
        v[0] = ControlPoint(c->Control_Points, i - 1);
      }
      if(i == N - 2) {
        if(c->beg == c->end) { v[3] = ControlPoint(c->Control_Points, 1); }
        else {
          v[3] = &temp2;
          v[3]->Pos.X = 2. * v[2]->Pos.X - v[1]->Pos.X;
          v[3]->Pos.Y = 2. * v[2]->Pos.Y - v[1]->Pos.Y;
          v[3]->Pos.Z = 2. * v[2]->Pos.Z - v[1]->Pos.Z;
          v[3]->pntOnGeometry = v[2]->pntOnGeometry * 2. - v[1]->pntOnGeometry;
        }
      }
      else {
        v[3] = ControlPoint(c->Control_Points, i + 2);
      }
      if(c->geometry) {
        SPoint2 pp = InterpolateCubicSpline(v, t, c->mat, t1, t2, c->geometry);
        SPoint3 pt = c->geometry->point(pp.x(), pp.y());
        V.Pos.X = pt.x();
        V.Pos.Y = pt.y();
        V.Pos.Z = pt.z();
      }
      else {
        InterpolateCatmullRom(v, t, V);
      }
    }
    break;
  }

  case MSH_SEGM_BND_LAYER:
    Msg::Debug("Cannot interpolate boundary layer curve");
    break;

  case MSH_SEGM_DISCRETE:
    Msg::Debug("Cannot interpolate discrete curve");
    break;

  default: Msg::Error("Unknown curve type %d in interpolation", c->Typ); break;
  }
  V.u = u;
  return V;
}

Vertex InterpolateCurve(Curve *c, double u, int const derivee)
{
  if(c->Num < 0) {
    Curve *C0 = FindCurve(-c->Num);
    if(!C0) {
      Msg::Error("Unknown curve %d", -c->Num);
      return Vertex(0., 0., 0.);
    }
    return InterpolateCurve(C0, C0->ubeg + (C0->uend - C0->ubeg) * (1.0 - u),
                            derivee);
  }

  if(derivee == 1) {
    Vertex V;
    if(InterpolateUBSGeometryFirstDer(c, u, V)) return V;
    const double eps = (c->Typ == MSH_SEGM_LINE) ? 1e-5 : fd_eps;
    const double eps1 = (u < eps) ? 0.0 : eps;
    const double eps2 = (u > 1 - eps) ? 0.0 : eps;
    const Vertex D0 = InterpolateCurvePoint(c, u - eps1);
    const Vertex D1 = InterpolateCurvePoint(c, u + eps2);
    const double inv_eps12 = 1.0 / (eps1 + eps2);
    V.Pos.X = (D1.Pos.X - D0.Pos.X) * inv_eps12;
    V.Pos.Y = (D1.Pos.Y - D0.Pos.Y) * inv_eps12;
    V.Pos.Z = (D1.Pos.Z - D0.Pos.Z) * inv_eps12;
    V.u = u;
    return V;
  }
  else if(derivee == 2) {
    Vertex V;
    if((c->Typ == MSH_SEGM_CIRC || c->Typ == MSH_SEGM_CIRC_INV ||
        c->Typ == MSH_SEGM_ELLI || c->Typ == MSH_SEGM_ELLI_INV) &&
       List_Nbr(c->Control_Points) >= 2) {
      // exact for circles and ellipses: differences of differences are too
      // noisy for the curvature computed from them
      bool inv = (c->Typ == MSH_SEGM_CIRC_INV || c->Typ == MSH_SEGM_ELLI_INV);
      double dt = c->Circle.t2 - c->Circle.t1;
      double theta = c->Circle.t1 + dt * (inv ? 1. - u : u) - c->Circle.incl;
      double x = -c->Circle.f1 * std::cos(theta);
      double y = -c->Circle.f2 * std::sin(theta);
      double ci = std::cos(c->Circle.incl), si = std::sin(c->Circle.incl);
      V.Pos.X = dt * dt * (x * ci - y * si);
      V.Pos.Y = dt * dt * (x * si + y * ci);
      V.Pos.Z = 0.;
      Projette(&V, c->Circle.invmat);
      V.u = u;
      return V;
    }
    const double eps = (c->Typ == MSH_SEGM_LINE) ? 1e-5 : fd_eps;
    const double eps1 = (u < eps) ? 0.0 : eps;
    const double eps2 = (u > 1 - eps) ? 0.0 : eps;
    const Vertex D0 = InterpolateCurve(c, u - eps1, 1);
    const Vertex D1 = InterpolateCurve(c, u + eps2, 1);
    const double inv_eps12 = 1.0 / (eps1 + eps2);
    V.Pos.X = (D1.Pos.X - D0.Pos.X) * inv_eps12;
    V.Pos.Y = (D1.Pos.Y - D0.Pos.Y) * inv_eps12;
    V.Pos.Z = (D1.Pos.Z - D0.Pos.Z) * inv_eps12;
    V.u = u;
    return V;
  }

  return InterpolateCurvePoint(c, u);
}

// Transfinite interpolation on a quadrangle :
// f(u,v) = (1-u)c4(v) + u c2(v) + (1-v)c1(u) + v c3(u)
//          - [ (1-u)(1-v)s1 + u(1-v)s2 + uv s3 + (1-u)v s4 ]

template <class T>
T TRAN_QUA(T const c1, T const c2, T const c3, T const c4, T const s1,
           T const s2, T const s3, T const s4, T const u, T const v)
{
  return (1.0 - u) * c4 + u * c2 + (1.0 - v) * c1 + v * c3 -
         ((1.0 - u) * (1.0 - v) * s1 + u * (1.0 - v) * s2 + u * v * s3 +
          (1.0 - u) * v * s4);
}

static Vertex TransfiniteQua(Vertex c1, Vertex c2, Vertex c3, Vertex c4,
                             Vertex s1, Vertex s2, Vertex s3, Vertex s4,
                             double u, double v)
{
  Vertex V;

  V.lc = TRAN_QUA(c1.lc, c2.lc, c3.lc, c4.lc, s1.lc, s2.lc, s3.lc, s4.lc, u, v);
  V.w = TRAN_QUA(c1.w, c2.w, c3.w, c4.w, s1.w, s2.w, s3.w, s4.w, u, v);
  V.Pos.X = TRAN_QUA(c1.Pos.X, c2.Pos.X, c3.Pos.X, c4.Pos.X, s1.Pos.X, s2.Pos.X,
                     s3.Pos.X, s4.Pos.X, u, v);
  V.Pos.Y = TRAN_QUA(c1.Pos.Y, c2.Pos.Y, c3.Pos.Y, c4.Pos.Y, s1.Pos.Y, s2.Pos.Y,
                     s3.Pos.Y, s4.Pos.Y, u, v);
  V.Pos.Z = TRAN_QUA(c1.Pos.Z, c2.Pos.Z, c3.Pos.Z, c4.Pos.Z, s1.Pos.Z, s2.Pos.Z,
                     s3.Pos.Z, s4.Pos.Z, u, v);
  return V;
}

// Transfinite interpolation on a triangle :
//
//            s3(1,1)
//              +
//            / |
//      c3  /   |
//        /     |  c2
//      /       |
//    /   c1    |
//   +----------+
//  s1(0,0)     s2(1,0)

// Old-style: TRAN_QUA with s1=s4=c4
//
// f(u,v) = u c2 (v) + (1-v) c1(u) + v c3(u) - u(1-v) s2 - uv s3
//
// u = v = 0     -----> x = c1(0) = s1 --> OK
// u = 1 ; v = 0 -----> x = c2(0) + c1(1) - s2 =  s2 --> OK
// u = 1 ; v = 1 -----> x = c2(1) + c3(1) - s3 =  s3 --> OK
// v = 0 --> u s2 + c1(u) - u s2 --> x = c1(u) --> OK
// u = 1 --> c2(v) + (1-v) s2 + v s3 -(1-v) s2  - v s3 --> x = c2(v) --> OK
// u = 0 --> (1-v) s1 + v s1 = s1 !!! not terrible (singular)

template <class T>
T TRAN_TRI(T const c1, T const c2, T const c3, T const s1, T const s2,
           T const s3, T const u, T const v)
{
  return u * c2 + (1.0 - v) * c1 + v * c3 - (u * (1.0 - v) * s2 + u * v * s3);
}

static Vertex TransfiniteTri(Vertex c1, Vertex c2, Vertex c3, const Vertex &s1,
                             Vertex s2, Vertex s3, double u, double v)
{
  Vertex V;
  V.lc = TRAN_TRI(c1.lc, c2.lc, c3.lc, s1.lc, s2.lc, s3.lc, u, v);
  V.w = TRAN_TRI(c1.w, c2.w, c3.w, s1.w, s2.w, s3.w, u, v);
  V.Pos.X =
    TRAN_TRI(c1.Pos.X, c2.Pos.X, c3.Pos.X, s1.Pos.X, s2.Pos.X, s3.Pos.X, u, v);
  V.Pos.Y =
    TRAN_TRI(c1.Pos.Y, c2.Pos.Y, c3.Pos.Y, s1.Pos.Y, s2.Pos.Y, s3.Pos.Y, u, v);
  V.Pos.Z =
    TRAN_TRI(c1.Pos.Z, c2.Pos.Z, c3.Pos.Z, s1.Pos.Z, s2.Pos.Z, s3.Pos.Z, u, v);
  return V;
}

// New-style:
//
// f(u,v) = (1-u) (c1(u-v) + c3(1-v)     - s1) +
//          (u-v) (c2(v)   + c1(u)       - s2) +
//            v   (c3(1-u) + c2(1-u+v)   - s3)
//
// u = v = 0 --> f(0,0) = s1 + s1 - s1     = s1
// u = v = 1 --> f(1,1) = s3 + s3 - s3     = s3
// u = 1 ; v = 0 --> f(1,1) = s2 + s2 - s2 = s2
// v = 0 --> (1-u)c1(u) + u c1(u) = c1(u) --> COOL

// FIXME: but what happens when v > u ? You interpolate the curves outside
// ubeg/uend... Argh.

template <class T>
T TRAN_TRIB(T const c1, T const c1b, T const c2, T const c2b, T const c3,
            T const c3b, T const s1, T const s2, T const s3, T const u,
            T const v)
{
  return (1.0 - u) * (c1 + c3b - s1) + (u - v) * (c2 + c1b - s2) +
         v * (c3 + c2b - s3);
}

static Vertex TransfiniteTriB(Vertex c1, Vertex c1b, Vertex c2, Vertex c2b,
                              Vertex c3, Vertex c3b, Vertex s1, Vertex s2,
                              Vertex s3, double u, double v)
{
  Vertex V;
  V.lc = TRAN_TRIB(c1.lc, c1b.lc, c2.lc, c2b.lc, c3.lc, c3b.lc, s1.lc, s2.lc,
                   s3.lc, u, v);
  V.w =
    TRAN_TRIB(c1.w, c1b.w, c2.w, c2b.w, c3.w, c3b.w, s1.w, s2.w, s3.w, u, v);
  V.Pos.X = TRAN_TRIB(c1.Pos.X, c1b.Pos.X, c2.Pos.X, c2b.Pos.X, c3.Pos.X,
                      c3b.Pos.X, s1.Pos.X, s2.Pos.X, s3.Pos.X, u, v);
  V.Pos.Y = TRAN_TRIB(c1.Pos.Y, c1b.Pos.Y, c2.Pos.Y, c2b.Pos.Y, c3.Pos.Y,
                      c3b.Pos.Y, s1.Pos.Y, s2.Pos.Y, s3.Pos.Y, u, v);
  V.Pos.Z = TRAN_TRIB(c1.Pos.Z, c1b.Pos.Z, c2.Pos.Z, c2b.Pos.Z, c3.Pos.Z,
                      c3b.Pos.Z, s1.Pos.Z, s2.Pos.Z, s3.Pos.Z, u, v);
  return V;
}

static void TransfiniteSph(Vertex S, Vertex center, Vertex *T)
{
  double r = std::sqrt(std::pow(S.Pos.X - center.Pos.X, 2) +
                       std::pow(S.Pos.Y - center.Pos.Y, 2) +
                       std::pow(S.Pos.Z - center.Pos.Z, 2));
  double s = std::sqrt(std::pow(T->Pos.X - center.Pos.X, 2) +
                       std::pow(T->Pos.Y - center.Pos.Y, 2) +
                       std::pow(T->Pos.Z - center.Pos.Z, 2));

  double const dirx = (T->Pos.X - center.Pos.X) / s;
  double const diry = (T->Pos.Y - center.Pos.Y) / s;
  double const dirz = (T->Pos.Z - center.Pos.Z) / s;

  T->Pos.X = center.Pos.X + r * dirx;
  T->Pos.Y = center.Pos.Y + r * diry;
  T->Pos.Z = center.Pos.Z + r * dirz;
}

static Vertex InterpolateRuledSurface(Surface *s, double u, double v)
{
  Curve *C[4] = {nullptr, nullptr, nullptr, nullptr};

  if(!List_Nbr(s->Generatrices)) {
    Msg::Error("No curves on boundary of ruled surface");
    return Vertex(0., 0., 0.);
  }

  for(int i = 0; i < std::min(List_Nbr(s->Generatrices), 4); i++) {
    C[i] = *(Curve **)List_Pointer_Fast(s->Generatrices, i);
    if(C[i]->Typ == MSH_SEGM_BND_LAYER || C[i]->Typ == MSH_SEGM_DISCRETE) {
      Msg::Error(
        "Cannot interpolate ruled surface with discrete bounding curves");
      return Vertex(0., 0., 0.);
    }
    if(!C[i]->beg || !C[i]->end) {
      Msg::Error("Cannot interpolate ruled surface if bounding curves don't "
                 "have end points");
      return Vertex(0., 0., 0.);
    }
  }

  // look up the original of a reversed curve once, as each curve can be
  // evaluated twice below
  Curve *R[4] = {nullptr, nullptr, nullptr, nullptr};
  for(int i = 0; i < std::min(List_Nbr(s->Generatrices), 4); i++)
    if(C[i]->Num < 0) R[i] = FindCurve(-C[i]->Num);
  auto curve = [&](int i, double t) {
    const double u = C[i]->ubeg + (C[i]->uend - C[i]->ubeg) * t;
    if(!R[i]) return InterpolateCurve(C[i], u, 0);
    return InterpolateCurve(
      R[i], R[i]->ubeg + (R[i]->uend - R[i]->ubeg) * (1.0 - u), 0);
  };

  Vertex *O = nullptr;
  bool isSphere = true;

  // Ugly hack: "fix" transfinite interpolation if we have a sphere
  // patch
  if(s->InSphereCenter) {
    // it's on a sphere: get the center
    O = s->InSphereCenter;
  }
  else {
    // try to be intelligent (hum)
    for(int i = 0; i < std::min(List_Nbr(s->Generatrices), 4); i++) {
      if(C[i]->Typ != MSH_SEGM_CIRC && C[i]->Typ != MSH_SEGM_CIRC_INV) {
        isSphere = false;
      }
      else if(isSphere) {
        if(!i) { O = ControlPoint(C[i]->Control_Points, 1); }
        else {
          Vertex *tmp = ControlPoint(C[i]->Control_Points, 1);
          if(CompareVertex(&O, &tmp)) isSphere = false;
        }
      }
    }
    if(isSphere) {
      double n[3] = {C[0]->Circle.invmat[0][2], C[0]->Circle.invmat[1][2],
                     C[0]->Circle.invmat[2][2]};
      bool isPlane = true;
      for(int i = 1; i < std::min(List_Nbr(s->Generatrices), 4); i++)
        isPlane &= (n[0] == C[i]->Circle.invmat[0][2] &&
                    n[1] == C[i]->Circle.invmat[1][2] &&
                    n[2] == C[i]->Circle.invmat[2][2]);
      if(isPlane) isSphere = false;
    }
  }

  Vertex *S[4], V[4], VB[3], T;
  if(s->Typ == MSH_SURF_REGL && List_Nbr(s->Generatrices) >= 4) {
    S[0] = C[0]->beg;
    S[1] = C[1]->beg;
    S[2] = C[2]->beg;
    S[3] = C[3]->beg;
    V[0] = curve(0, u);
    V[1] = curve(1, v);
    V[2] = curve(2, 1. - u);
    V[3] = curve(3, 1. - v);
    T =
      TransfiniteQua(V[0], V[1], V[2], V[3], *S[0], *S[1], *S[2], *S[3], u, v);
    if(isSphere) TransfiniteSph(*S[0], *O, &T);
  }
  else if(List_Nbr(s->Generatrices) >= 3) {
    S[0] = C[0]->beg;
    S[1] = C[1]->beg;
    S[2] = C[2]->beg;
    if(CTX::instance()->geom.oldRuledSurface) {
      V[0] = curve(0, u);
      V[1] = curve(1, v);
      V[2] = curve(2, 1. - u);
      T = TransfiniteTri(V[0], V[1], V[2], *S[0], *S[1], *S[2], u, v);
    }
    else {
      V[0] = curve(0, u - v);
      V[1] = curve(1, v);
      V[2] = curve(2, 1. - u);
      VB[0] = curve(0, u);
      VB[1] = curve(1, 1 - u + v);
      VB[2] = curve(2, 1. - v);
      T = TransfiniteTriB(V[0], VB[0], V[1], VB[1], V[2], VB[2], *S[0], *S[1],
                          *S[2], u, v);
    }
    if(isSphere) { TransfiniteSph(*S[0], *O, &T); }
  }

  return T;
}

static Vertex InterpolateExtrudedSurface(Surface *s, double u, double v)
{
  Curve *c = FindCurve(s->Extrude->geo.Source);

  // find position of c in the list of generatrices
  int num = -1;
  for(int i = 0; i < List_Nbr(s->Generatrices); i++) {
    if(c == *(Curve **)List_Pointer(s->Generatrices, i)) {
      num = i;
      break;
    }
  }

  Vertex T;

  if(num < 0) {
    Msg::Error("Unknown curve in extruded surface");
    return T;
  }

  switch(num) {
  case 0:
    T = InterpolateCurve(c, c->ubeg + (c->uend - c->ubeg) * u, 0);
    s->Extrude->Extrude(v, T.Pos.X, T.Pos.Y, T.Pos.Z);
    return T;
  case 1:
    T = InterpolateCurve(c, c->ubeg + (c->uend - c->ubeg) * v, 0);
    s->Extrude->Extrude(1. - u, T.Pos.X, T.Pos.Y, T.Pos.Z);
    return T;
  case 2:
    T = InterpolateCurve(c, c->ubeg + (c->uend - c->ubeg) * (1. - u), 0);
    s->Extrude->Extrude(1. - v, T.Pos.X, T.Pos.Y, T.Pos.Z);
    return T;
  default:
    T = InterpolateCurve(c, c->ubeg + (c->uend - c->ubeg) * (1. - v), 0);
    s->Extrude->Extrude(u, T.Pos.X, T.Pos.Y, T.Pos.Z);
    return T;
  }
}

Vertex InterpolateSurface(Surface *s, double u, double v, int derivee, int u_v)
{
  if(derivee == 1) {
    Vertex D[4];
    if(u_v == 1) {
      if(u - fd_eps < 0.0) {
        D[0] = InterpolateSurface(s, u, v, 0, 0);
        D[1] = InterpolateSurface(s, u + fd_eps, v, 0, 0);
      }
      else {
        D[0] = InterpolateSurface(s, u - fd_eps, v, 0, 0);
        D[1] = InterpolateSurface(s, u, v, 0, 0);
      }
    }
    else {
      if(v - fd_eps < 0.0) {
        D[0] = InterpolateSurface(s, u, v, 0, 0);
        D[1] = InterpolateSurface(s, u, v + fd_eps, 0, 0);
      }
      else {
        D[0] = InterpolateSurface(s, u, v - fd_eps, 0, 0);
        D[1] = InterpolateSurface(s, u, v, 0, 0);
      }
    }
    return Vertex((D[1].Pos.X - D[0].Pos.X) * inv_fd_eps,
                  (D[1].Pos.Y - D[0].Pos.Y) * inv_fd_eps,
                  (D[1].Pos.Z - D[0].Pos.Z) * inv_fd_eps);
  }
  else if(derivee == 2) {
    Vertex D[2];
    if(u_v == 1) { // dudu
      if(u - fd_eps < 0.0) {
        D[0] = InterpolateSurface(s, u, v, 1, 1);
        D[1] = InterpolateSurface(s, u + fd_eps, v, 1, 1);
      }
      else {
        D[0] = InterpolateSurface(s, u - fd_eps, v, 1, 1);
        D[1] = InterpolateSurface(s, u, v, 1, 1);
      }
    }
    else if(u_v == 2) { // dvdv
      if(v - fd_eps < 0.0) {
        D[0] = InterpolateSurface(s, u, v, 1, 2);
        D[1] = InterpolateSurface(s, u, v + fd_eps, 1, 2);
      }
      else {
        D[0] = InterpolateSurface(s, u, v - fd_eps, 1, 2);
        D[1] = InterpolateSurface(s, u, v, 1, 2);
      }
    }
    else { // dudv
      if(v - fd_eps < 0.0) {
        D[0] = InterpolateSurface(s, u, v, 1, 1);
        D[1] = InterpolateSurface(s, u, v + fd_eps, 1, 1);
      }
      else {
        D[0] = InterpolateSurface(s, u, v - fd_eps, 1, 1);
        D[1] = InterpolateSurface(s, u, v, 1, 1);
      }
    }
    return Vertex((D[1].Pos.X - D[0].Pos.X) * inv_fd_eps,
                  (D[1].Pos.Y - D[0].Pos.Y) * inv_fd_eps,
                  (D[1].Pos.Z - D[0].Pos.Z) * inv_fd_eps);
  }

  if(s->geometry) {
    SPoint3 p = s->geometry->point(u, v);
    return Vertex(p.x(), p.y(), p.z());
  }

  // Warning: we use the exact extrusion formula so we can create exact surfaces
  // of revolution. This WILL fail if the surface is transformed after the
  // extrusion: in that case set the exactExtrusion option to 0 to use the
  // normal code path
  if(CTX::instance()->geom.exactExtrusion && s->Extrude &&
     s->Extrude->geo.Mode == EXTRUDED_ENTITY && s->Typ != MSH_SURF_PLAN
     && s->Typ != MSH_SURF_BND_LAYER)
    return InterpolateExtrudedSurface(s, u, v);

  switch(s->Typ) {
  case MSH_SURF_REGL:
  case MSH_SURF_TRIC: return InterpolateRuledSurface(s, u, v);
  case MSH_SURF_PLAN:
    Msg::Error("Should not interpolate plane surface here");
    return Vertex(0., 0., 0.);
  case MSH_SURF_BND_LAYER:
    Msg::Debug("Cannot interpolate boundary layer surface");
    return Vertex(0., 0., 0.);
  case MSH_SURF_DISCRETE:
    Msg::Debug("Cannot interpolate discrete surface");
    return Vertex(0., 0., 0.);
  default:
    Msg::Error("Unknown surface type in interpolation");
    return Vertex(0., 0., 0.);
  }
}

// the same finite differences as InterpolateSurface(s, u, v, 1, 1) and
// InterpolateSurface(s, u, v, 1, 2), which both evaluate the point at (u, v)
void InterpolateSurfaceFirstDer(Surface *s, double u, double v, Vertex &du,
                                Vertex &dv)
{
  const Vertex c = InterpolateSurface(s, u, v, 0, 0);
  auto diff = [](const Vertex &a, const Vertex &b) {
    return Vertex((b.Pos.X - a.Pos.X) * inv_fd_eps,
                  (b.Pos.Y - a.Pos.Y) * inv_fd_eps,
                  (b.Pos.Z - a.Pos.Z) * inv_fd_eps);
  };
  if(u - fd_eps < 0.0)
    du = diff(c, InterpolateSurface(s, u + fd_eps, v, 0, 0));
  else
    du = diff(InterpolateSurface(s, u - fd_eps, v, 0, 0), c);
  if(v - fd_eps < 0.0)
    dv = diff(c, InterpolateSurface(s, u, v + fd_eps, 0, 0));
  else
    dv = diff(InterpolateSurface(s, u, v - fd_eps, 0, 0), c);
}
