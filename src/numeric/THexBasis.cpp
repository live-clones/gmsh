// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include "THexBasis.h"
#include "THex.h"
#include "GmshMessage.h"

// the reference element, nodes and closures of MSH_HEX_8, with the THex type
THexBasis::THexBasis(int tag) : nodalBasis(MSH_HEX_8)
{
  type = tag;
  const THex::ClassInfo *c = THex::getClass(tag);
  if(!c) Msg::Error("THexBasis: type %d is not a THex", tag);
  for(int f = 0; f < 6; f++) _states[f] = c ? c->states[f] : 0;
}

// On each branch of the min() of the phi_F, every term of every N_i is a
// constant times a product of three linear functions p_a + q_a x_a of the
// coordinates x = (1 + u) / 2 in [0, 1]^3, one per axis: its derivatives of any
// order are products of p_a + q_a x_a (not derived along a) and q_a (derived
// once along a; twice or more along a gives 0). The derivatives with respect to
// u are those with respect to x times (1/2)^order.
void THexBasis::_evaluate(double u, double v, double w, int order,
                          double out[8][27]) const
{
  const double x[3] = {(1. + u) / 2., (1. + v) / 2., (1. + w) / 2.};
  const int n = order == 0 ? 1 : order == 1 ? 3 : order == 2 ? 9 : 27;
  const double scale = order == 0 ? 1. :
                       order == 1 ? 0.5 :
                       order == 2 ? 0.25 :
                                    0.125;
  for(int i = 0; i < 8; i++)
    for(int d = 0; d < n; d++) out[i][d] = 0.;

  // add c * prod_a (p[a] + q[a] x[a]) to the function of node i
  auto add = [&](int i, double c, const double p[3], const double q[3]) {
    const double l[3] = {p[0] + q[0] * x[0], p[1] + q[1] * x[1],
                         p[2] + q[2] * x[2]};
    for(int d = 0; d < n; d++) {
      // the number of derivatives along each axis
      int m[3] = {0, 0, 0};
      if(order == 1)
        m[d]++;
      else if(order == 2) {
        m[d / 3]++;
        m[d % 3]++;
      }
      else if(order == 3) {
        m[d / 9]++;
        m[d / 3 % 3]++;
        m[d % 3]++;
      }
      double val = c * scale;
      for(int a = 0; a < 3 && val != 0.; a++)
        val *= (m[a] == 0) ? l[a] : (m[a] == 1) ? q[a] : 0.;
      out[i][d] += val;
    }
  };

  // Q1: the factor of axis a is x_a at the nodes with u_a = +1, 1 - x_a else
  static const int sign[8][3] = {{-1, -1, -1}, {1, -1, -1}, {1, 1, -1},
                                 {-1, 1, -1},  {-1, -1, 1}, {1, -1, 1},
                                 {1, 1, 1},    {-1, 1, 1}};
  for(int i = 0; i < 8; i++) {
    double p[3], q[3];
    for(int a = 0; a < 3; a++) {
      p[a] = sign[i][a] > 0 ? 0. : 1.;
      q[a] = sign[i][a] > 0 ? 1. : -1.;
    }
    add(i, 1., p, q);
  }

  // the split faces: sigma (1 - d_F) phi_F, phi_F on the branch of (s, t)
  static const double sigma[4] = {1., -1., -1., 1.};
  for(int f = 0; f < 6; f++) {
    if(!_states[f]) continue;
    const int a = THex::faceAxes[f][0], b = THex::faceAxes[f][1],
              c = THex::faceAxes[f][2];
    double p[3], q[3], coef;
    // 1 - d_F
    p[a] = (f & 1) ? 0. : 1.;
    q[a] = (f & 1) ? 1. : -1.;
    const double s = x[b], t = x[c];
    if(_states[f] == 1) { // min(s (1 - t), t (1 - s))
      coef = 1.;
      if(s <= t) { // s (1 - t)
        p[b] = 0.;
        q[b] = 1.;
        p[c] = 1.;
        q[c] = -1.;
      }
      else { // t (1 - s)
        p[b] = 1.;
        q[b] = -1.;
        p[c] = 0.;
        q[c] = 1.;
      }
    }
    else { // -min(s t, (1 - s) (1 - t))
      coef = -1.;
      if(s + t >= 1.) { // (1 - s) (1 - t)
        p[b] = 1.;
        q[b] = -1.;
        p[c] = 1.;
        q[c] = -1.;
      }
      else { // s t
        p[b] = 0.;
        q[b] = 1.;
        p[c] = 0.;
        q[c] = 1.;
      }
    }
    for(int j = 0; j < 4; j++)
      add(THex::faceNodes[f][j], sigma[j] * coef, p, q);
  }
}

void THexBasis::f(double u, double v, double w, double *sf) const
{
  double out[8][27];
  _evaluate(u, v, w, 0, out);
  for(int i = 0; i < 8; i++) sf[i] = out[i][0];
}

void THexBasis::f(const fullMatrix<double> &coord, fullMatrix<double> &sf) const
{
  double out[8][27];
  sf.resize(coord.size1(), 8);
  for(int p = 0; p < coord.size1(); p++) {
    _evaluate(coord(p, 0), coord.size2() > 1 ? coord(p, 1) : 0.,
              coord.size2() > 2 ? coord(p, 2) : 0., 0, out);
    for(int i = 0; i < 8; i++) sf(p, i) = out[i][0];
  }
}

void THexBasis::f(double u, double v, double w, int i, double *sf) const
{
  if(i < 0 || i >= 8) {
    Msg::Error("Node out of range for THex basis");
    return;
  }
  double out[8][27];
  _evaluate(u, v, w, 0, out);
  *sf = out[i][0];
}

void THexBasis::df(double u, double v, double w, double grads[][3]) const
{
  double out[8][27];
  _evaluate(u, v, w, 1, out);
  for(int i = 0; i < 8; i++)
    for(int d = 0; d < 3; d++) grads[i][d] = out[i][d];
}

void THexBasis::df(const fullMatrix<double> &coord,
                   fullMatrix<double> &dfm) const
{
  double out[8][27];
  dfm.resize(coord.size1() * 3, 8, false);
  for(int p = 0; p < coord.size1(); p++) {
    _evaluate(coord(p, 0), coord.size2() > 1 ? coord(p, 1) : 0.,
              coord.size2() > 2 ? coord(p, 2) : 0., 1, out);
    for(int i = 0; i < 8; i++)
      for(int d = 0; d < 3; d++) dfm(3 * p + d, i) = out[i][d];
  }
}

void THexBasis::df(double u, double v, double w, int i, double grad[3]) const
{
  if(i < 0 || i >= 8) {
    Msg::Error("Node out of range for THex basis gradient");
    return;
  }
  double out[8][27];
  _evaluate(u, v, w, 1, out);
  for(int d = 0; d < 3; d++) grad[d] = out[i][d];
}

void THexBasis::ddf(double u, double v, double w, double hess[][3][3]) const
{
  double out[8][27];
  _evaluate(u, v, w, 2, out);
  for(int i = 0; i < 8; i++)
    for(int a = 0; a < 3; a++)
      for(int b = 0; b < 3; b++) hess[i][a][b] = out[i][3 * a + b];
}

void THexBasis::dddf(double u, double v, double w,
                     double third[][3][3][3]) const
{
  double out[8][27];
  _evaluate(u, v, w, 3, out);
  for(int i = 0; i < 8; i++)
    for(int a = 0; a < 3; a++)
      for(int b = 0; b < 3; b++)
        for(int c = 0; c < 3; c++)
          third[i][a][b][c] = out[i][9 * a + 3 * b + c];
}
