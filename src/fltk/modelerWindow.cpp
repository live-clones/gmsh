// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Scroll.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Tile.H>
#include <FL/fl_draw.H>
#include "FlGui.h"
#include "drawContext.h"
#include "editorWindow.h"
#include "fileDialogs.h"
#include "graphicWindow.h"
#include "paletteWindow.h"
#include "windowPlacement.h"
#include "modelerWindow.h"
#include "Actions.h"
#include "Context.h"
#include "GModel.h"
#include "GmshMessage.h"
#include "OS.h"
#include "OpenFile.h"
#include "PView.h"
#include "PViewDataList.h"
#include "PViewOptions.h"
#include "ScriptStyles.h"
#include "StringUtils.h"
#include "scriptFeatures.h"
#include "scriptStringInterface.h"
#if defined(HAVE_DISCRETECAD)
#include "DiscreteCADModeler.h"
#endif

// the script of the current model: its .geo file, if it is one
static std::string scriptFile()
{
  std::string f = GModel::current()->getFileName();
  std::vector<std::string> split = SplitFileName(f);
  if(split[2] != ".geo" || StatFile(f)) return "";
  return f;
}

static std::string readScript(const std::string &f)
{
  std::string text;
  FILE *fp = Fopen(f.c_str(), "rb");
  if(!fp) return text;
  char buf[4096];
  for(std::size_t n; (n = fread(buf, 1, sizeof(buf), fp));) text.append(buf, n);
  fclose(fp);
  return text;
}

// what a feature shows after its label: its size, its radius, its operands
static std::string summary(const scriptFeature &f)
{
  std::map<std::string, std::string> v(f.fields.begin(), f.fields.end());
  if(f.kind == "shape") {
    if(f.name == "add_box")
      return v["Size X"] + " x " + v["Size Y"] + " x " + v["Size Z"];
    if(f.name == "add_cone") return "r " + v["Radius 1"] + " -> " + v["Radius 2"];
    if(f.name == "add_torus") return "r " + v["Radius 1"] + ", " + v["Radius 2"];
    if(v.count("Radius")) return "r " + v["Radius"];
    return "";
  }
  if(f.kind == "boolean") return v["Object"] + " . " + v["Tool"];
  if(f.kind == "fillet") return "r " + v["Radius"] + " . Curve{" + v["Curves"] + "}";
  if(f.kind == "import" && f.fields.size() > 1) return "angle " + v["Angle"];
  if(f.kind == "heal")
    return (v["Surfaces"].empty() ? "all the triangulations" : v["Surfaces"]) +
           (v["Tolerance"].empty() ? "" : ", tolerance " + v["Tolerance"]);
  if(f.kind == "classify") {
    std::string s = "angle " + v["Angle"];
    if(v["Curve angle"].size()) s += ", curves " + v["Curve angle"];
    return s;
  }
  if(f.kind == "recognize")
    return (v["Shapes"].empty() ? "all the classified surfaces" : v["Shapes"]) +
           (v["Tolerance"].empty() ? "" : ", tolerance " + v["Tolerance"]);
  return "";
}

// what a field of a feature means when it is empty
static const char *emptyField(const scriptFeature &f, const std::string &name)
{
  if(name == "Surfaces" && f.kind == "heal")
    return "Empty: all the triangulations as read";
  if(name == "Surfaces" && f.kind == "classify")
    return "Empty: all the triangulations as read";
  if(name == "Shapes" && f.kind == "recognize")
    return "Empty: all the classified surfaces";
  if(name == "Shapes") return "Empty: all the shapes";
  if(name == "Curve angle")
    return "Empty: Pi, the curves not split where they turn";
  if(name == "Tolerance" && f.kind == "heal")
    return "Empty: proposed from the distances between the free edges, "
           "between the cracks and the gaps between parts (see the report)";
  if(name == "Tolerance")
    return "Empty: Geometry.DiscreteTolerance times the size of the "
           "classified surfaces (the planes, spheres, cylinders, cones and "
           "tori within it made exact, and splitting smooth faces)";
  return nullptr;
}

// what a step of the import of triangulations did, as the discrete CAD
// modeler reported it: the reports of the steps of the script, as last read,
// are the last ones made (empty if there is none)
#if defined(HAVE_DISCRETECAD)
static const DiscreteCAD_Internals::Report *
stepReport(const std::vector<scriptFeature> &features, int index)
{
  auto step = [](const scriptFeature &f) {
    return !f.suppressed && (f.kind == "import" || f.kind == "heal" ||
                             f.kind == "classify" || f.kind == "recognize");
  };
  if(index < 0 || index >= (int)features.size() || !step(features[index]))
    return nullptr;
  int n = 0, k = 0;
  for(int i = 0; i < (int)features.size(); i++) {
    if(!step(features[i])) continue;
    if(i < index) k++;
    n++;
  }
  DiscreteCAD_Internals *d = GModel::current()->getDiscreteCADInternals();
  if(!d) return nullptr;
  const std::vector<DiscreteCAD_Internals::Report> &r = d->getReports();
  const int i = (int)r.size() - n + k;
  return i >= 0 ? &r[i] : nullptr;
}

// the options of the views of the reports: their values from 0 (blue) to 1
// (red), the points and the lines large
static PView *colored(PView *v)
{
  PViewOptions *o = v->getOptions();
  o->rangeType = PViewOptions::Custom;
  o->customMin = 0.;
  o->customMax = 1.;
  o->showScale = 0;
  o->pointSize = 8.;
  o->pointType = 1;
  o->lineWidth = 4.;
  o->lineType = 1;
  return v;
}

// a view of the things an item of a report shows: its points, lines or
// triangles, colored by their values (a constant value in red)
static PView *reportView(const std::string &name,
                         const DiscreteCAD_Internals::ReportItem &item)
{
  DiscreteCAD_Internals *d = GModel::current()->getDiscreteCADInternals();
  if(!d) return nullptr;
  const std::vector<std::array<double, 3> > &x = d->getNodes();
  PViewDataList *data = new PViewDataList();
  const int type = item.dim == 0 ? TYPE_PNT : item.dim == 1 ? TYPE_LIN : TYPE_TRI;
  const std::size_t nn = item.dim + 1;
  for(std::size_t e = 0; e < item.values.size(); e++) {
    std::vector<double> *l = data->incrementList(1, type);
    for(int k = 0; k < 3; k++)
      for(std::size_t m = 0; m < nn; m++) l->push_back(x[item.nodes[nn * e + m]][k]);
    for(std::size_t m = 0; m < nn; m++) l->push_back(item.values[e]);
  }
  data->setName(name);
  data->setFileName(name + ".pos");
  data->finalize();
  return colored(new PView(data));
}

// the views of the zipping of heal within a tolerance: the item of its
// report each one shows, the things done within it or not, their dimension
// and their color
struct zipShown {
  const char *label;
  std::size_t item;
  bool done;
  int dim;
  double value;
};
static const zipShown zipViews[6] = {
  {"Free edges zipped", 0, true, 1, 0.},
  {"Free edges left open", 0, false, 1, 1.},
  {"Nodes merged into others", 1, true, 0, 0.3},
  {"Nodes inserted into free edges (T-junctions)", 2, true, 0, 0.6},
  {"Merges and insertions refused (non-manifold)", 3, true, 1, 0.8},
  {"Pieces closed by the zipping", 4, true, 2, 0.45}};

static void zipData(const DiscreteCAD_Internals::Zip &zip, int kind,
                    double tolerance, const std::vector<std::array<double, 3> > &x,
                    PViewDataList *data)
{
  const zipShown &z = zipViews[kind];
  if(z.item >= zip.items.size()) return;
  const DiscreteCAD_Internals::ReportItem &item = zip.items[z.item];
  const int type = z.dim == 0 ? TYPE_PNT : z.dim == 1 ? TYPE_LIN : TYPE_TRI;
  // (the nodes merged: the first ones of their lines)
  const std::size_t nn = item.dim + 1, m = z.dim + 1;
  for(std::size_t e = 0; e < item.values.size(); e++) {
    if((item.values[e] <= tolerance) != z.done) continue;
    std::vector<double> *l = data->incrementList(1, type);
    for(int k = 0; k < 3; k++)
      for(std::size_t j = 0; j < m; j++) l->push_back(x[item.nodes[nn * e + j]][k]);
    for(std::size_t j = 0; j < m; j++) l->push_back(z.value);
  }
}

// the views of the analytic surfaces of recognize within a tolerance: the
// classified faces made exact whole on each type of surface, and the others,
// and their colors
static const char *fitViews[6] = {
  "Faces made exact on planes", "Faces made exact on spheres",
  "Faces made exact on cylinders", "Faces made exact on cones",
  "Faces made exact on tori",
  "Faces left (split where they are exact, else triangulated)"};
static const double fitValues[6] = {0.1, 0.3, 0.5, 0.65, 0.8, 1.};

// the type of surface each classified face is made exact on, whole, within a
// tolerance (NONE: split where it is exact, else left as triangulated)
static std::vector<int> fitTypes(const DiscreteCAD_Internals::Fit &fit,
                                 double tolerance)
{
  std::vector<int> t(fit.deviations.size());
  for(std::size_t i = 0; i < t.size(); i++)
    t[i] = (int)simplestSurface(fit.deviations[i], tolerance, fit.rounding[i]);
  return t;
}

static void fitData(const DiscreteCAD_Internals::Fit &fit, int kind,
                    double tolerance, const std::vector<std::array<double, 3> > &x,
                    PViewDataList *data)
{
  const std::vector<int> types = fitTypes(fit, tolerance);
  const int want = kind < 5 ? kind + 1 : 0;
  const DiscreteCAD_Internals::ReportItem &item = fit.faces;
  for(std::size_t e = 0; e < item.values.size(); e++) {
    if(types[(std::size_t)item.values[e]] != want) continue;
    std::vector<double> *l = data->incrementList(1, TYPE_TRI);
    for(int k = 0; k < 3; k++)
      for(int j = 0; j < 3; j++) l->push_back(x[item.nodes[3 * e + j]][k]);
    for(int j = 0; j < 3; j++) l->push_back(fitValues[kind]);
  }
}

// the number, its thousands apart
static std::string grouped(long n)
{
  const std::string s = std::to_string(n < 0 ? -n : n);
  std::string g = n < 0 ? "-" : "";
  for(std::size_t i = 0; i < s.size(); i++) {
    if(i && (s.size() - i) % 3 == 0) g += ' ';
    g += s[i];
  }
  return g;
}

static std::string counted(long n, const char *one, const char *many)
{
  return grouped(n) + " " + (n == 1 ? one : many);
}

// the last event of the zipping within a tolerance (0: before the first)
static std::size_t zipState(const std::vector<double> &levels, double tolerance)
{
  auto it = std::upper_bound(levels.begin(), levels.end(), tolerance);
  return it == levels.begin() ? 0 : it - levels.begin() - 1;
}

// the classified faces made exact whole within a tolerance
static int fitExact(const std::vector<std::array<double, 6> > &deviations,
                    const std::vector<double> &rounding, double tolerance)
{
  int n = 0;
  for(std::size_t i = 0; i < deviations.size(); i++)
    if(simplestSurface(deviations[i], tolerance, rounding[i]) !=
       DiscreteCADAnalyticSurface::NONE)
      n++;
  return n;
}

// The ruler of a tolerance (of the zipping of heal, of the analytic surfaces
// of recognize), on a logarithmic scale: bands of numbers as the tolerance
// grows (from their least to their most), each with what it is at the
// cursor, the distances the tolerance is proposed from (by half decades, on
// a logarithmic scale), the tolerance at the cursor (dragged, or moved by
// the arrows; Home: the one proposed, marked)
class toleranceRuler : public Fl_Widget {
public:
  struct Band {
    std::function<std::string(double)> label;
    std::function<int(double)> value;
  };

private:
  double _lo, _hi, _tolerance, _proposed;
  int _first;
  std::vector<int> _counts;
  std::string _histogram;
  std::vector<Band> _bands;
  bool _dragged = false;
  int _left() const { return x() + 8; }
  int _right() const { return x() + w() - 8; }
  int _px(double t) const
  {
    const double l = std::log10(std::max(t, 1e-300));
    return _left() + (int)std::lround((l - _lo) / (_hi - _lo) * (_right() - _left()));
  }
  double _at(int px) const
  {
    const double f = (double)(px - _left()) / std::max(1, _right() - _left());
    return std::pow(10., _lo + std::max(0., std::min(1., f)) * (_hi - _lo));
  }
  void _set(double t)
  {
    t = std::max(std::pow(10., _lo), std::min(std::pow(10., _hi), t));
    if(t == _tolerance) return;
    _tolerance = t;
    redraw();
    do_callback();
  }

public:
  // (from 10^lo to 10^hi, widened to half decades; the distances by half
  // decades from first)
  toleranceRuler(int x, int y, int w, int h, double lo, double hi, int first,
                 const std::vector<int> &counts, const std::string &histogram,
                 const std::vector<Band> &bands, double proposed,
                 double tolerance)
    : Fl_Widget(x, y, w, h), _proposed(proposed), _first(first),
      _counts(counts), _histogram(histogram), _bands(bands)
  {
    if(!(hi > lo)) {
      lo = -9.;
      hi = 0.;
    }
    _lo = std::floor(2. * lo) / 2.;
    _hi = std::ceil(2. * hi) / 2.;
    _tolerance = std::max(std::pow(10., _lo), std::min(std::pow(10., _hi), tolerance));
    box(FL_DOWN_BOX);
    color(FL_BACKGROUND2_COLOR);
  }
  double value() const { return _tolerance; }
  // (the cursor dragged, not released yet)
  bool dragged() const { return _dragged; }
  int handle(int event)
  {
    switch(event) {
    case FL_PUSH:
    case FL_DRAG: {
      if(event == FL_PUSH) take_focus();
      _dragged = true;
      // (the proposed one within a few pixels)
      const int px = Fl::event_x();
      _set(_proposed > 0. && std::abs(px - _px(_proposed)) <= 4 ? _proposed : _at(px));
      return 1;
    }
    case FL_RELEASE:
      _dragged = false;
      do_callback();
      return 1;
    case FL_FOCUS:
    case FL_UNFOCUS: redraw(); return 1;
    case FL_KEYBOARD:
      if(Fl::event_key() == FL_Left || Fl::event_key() == FL_Right) {
        _set(_tolerance * std::pow(10., Fl::event_key() == FL_Left ? -0.05 : 0.05));
        return 1;
      }
      if(Fl::event_key() == FL_Home && _proposed > 0.) {
        _set(_proposed);
        return 1;
      }
      break;
    }
    return Fl_Widget::handle(event);
  }
  void draw()
  {
    draw_box();
    fl_push_clip(x() + 2, y() + 2, w() - 4, h() - 4);
    const int fs = FL_NORMAL_SIZE - 2;
    fl_font(FL_HELVETICA, fs);
    const int left = _left(), right = _right();
    const int top = y() + fs + 8, bottom = y() + h() - fs - 8;
    const int rows = (int)_bands.size() + 1, bh = (bottom - top) / rows;
    const Fl_Color ink = FL_FOREGROUND_COLOR;
    const Fl_Color faint = fl_color_average(ink, color(), 0.15);
    const Fl_Color muted = fl_color_average(ink, color(), 0.45);
    // (the decades, and the rows)
    fl_color(faint);
    for(double d = std::ceil(_lo); d <= _hi; d += 1.) {
      const int px = _px(std::pow(10., d));
      fl_line(px, top, px, bottom);
    }
    for(int b = 0; b <= rows; b++) fl_line(left, top + b * bh, right, top + b * bh);
    // (the bands)
    for(int b = 0; b < (int)_bands.size(); b++) {
      fl_color(muted);
      fl_draw(_bands[b].label(_tolerance).c_str(), left + 3, top + b * bh + fs + 1);
      std::vector<int> v;
      for(int px = left; px <= right; px++) v.push_back(_bands[b].value(_at(px)));
      const int lo = *std::min_element(v.begin(), v.end());
      const int hi = std::max(lo + 1, *std::max_element(v.begin(), v.end()));
      const int y0 = top + b * bh + fs + 6, y1 = top + (b + 1) * bh - 4;
      fl_color(ink);
      fl_line_style(FL_SOLID, 2);
      fl_begin_line();
      for(int px = left; px <= right; px++) {
        const double f = (double)(v[px - left] - lo) / (hi - lo);
        fl_vertex(px, y1 - f * (y1 - y0));
      }
      fl_end_line();
      fl_line_style(0);
    }
    // (the distances, by half decades, on a logarithmic scale)
    fl_color(muted);
    fl_draw(_histogram.c_str(), left + 3, top + (rows - 1) * bh + fs + 1);
    int most = 1;
    for(int c : _counts) most = std::max(most, c);
    const int y0 = top + (rows - 1) * bh + fs + 6, y1 = bottom - 1;
    for(std::size_t i = 0; i < _counts.size(); i++) {
      if(!_counts[i]) continue;
      const int a = _px(std::pow(10., 0.5 * (_first + (int)i)));
      const int b = std::min(right, _px(std::pow(10., 0.5 * (_first + (int)i + 1))));
      if(a >= right) break;
      const int hh = std::max(
        1, (int)std::lround(std::log10(1. + _counts[i]) / std::log10(1. + most) *
                            (y1 - y0)));
      fl_rectf(a + 1, y1 - hh, std::max(1, b - a - 2), hh);
    }
    // (the decades, written below)
    fl_color(muted);
    int last = -1000;
    for(double d = std::ceil(_lo); d <= _hi; d += 1.) {
      char s[16];
      if(d == 0.)
        snprintf(s, sizeof(s), "1");
      else
        snprintf(s, sizeof(s), "1e%d", (int)d);
      const int px = _px(std::pow(10., d)), tw = (int)fl_width(s);
      const int at = std::max(left, std::min(right - tw, px - tw / 2));
      if(at < last + 6) continue;
      fl_draw(s, at, bottom + fs + 3);
      last = at + tw;
    }
    // (the proposed tolerance, marked above)
    char s[64];
    snprintf(s, sizeof(s), "%.3g", _tolerance);
    std::string cursor = s;
    if(_proposed > 0.) {
      const int pp = _px(_proposed);
      fl_color(ink);
      fl_polygon(pp - 4, top - 6, pp + 4, top - 6, pp, top);
      if(_px(_tolerance) == pp)
        cursor += " (proposed)";
      else {
        const int tw = (int)fl_width("proposed");
        if(std::abs(_px(_tolerance) - pp) > tw + (int)fl_width(s))
          fl_draw("proposed", std::max(left, std::min(right - tw, pp - tw / 2)),
                  y() + fs + 1);
      }
    }
    // (the cursor, its tolerance above)
    const int pc = _px(_tolerance);
    fl_color(Fl::focus() == this ? FL_SELECTION_COLOR :
                                   fl_color_average(FL_SELECTION_COLOR, ink, 0.8));
    fl_line_style(FL_SOLID, 2);
    fl_line(pc, top - 2, pc, bottom);
    fl_line_style(0);
    const int tw = (int)fl_width(cursor.c_str());
    fl_draw(cursor.c_str(), std::max(left, std::min(right - tw, pc - tw / 2)),
            y() + fs + 1);
    fl_pop_clip();
  }
};

// The panels of the tolerances of heal (the zipping of the cracks) and of
// recognize (the analytic surfaces): whether a step has one, its ruler, the
// tolerance it used, what is done within a tolerance, in words, and the
// views of what is done (their labels, their data)
static bool hasPanel(const DiscreteCAD_Internals::Report &r,
                     const std::string &kind)
{
  if(kind == "heal") return r.zip.levels.size() > 1;
  if(kind == "recognize") return !r.fit.deviations.empty();
  return false;
}

static double panelUsed(const DiscreteCAD_Internals::Report &r,
                        const std::string &kind)
{
  if(kind == "heal") return r.zip.tolerance > 0. ? r.zip.tolerance : r.zip.proposed;
  return r.fit.tolerance;
}

static toleranceRuler *panelRuler(const DiscreteCAD_Internals::Report &r,
                                  const std::string &kind, int x, int y, int w,
                                  int h, double tolerance)
{
  std::vector<toleranceRuler::Band> bands;
  if(kind == "heal") {
    const DiscreteCAD_Internals::Zip &zip = r.zip;
    const std::vector<double> levels = zip.levels;
    const std::vector<int> free = zip.free, closed = zip.closed;
    bands.push_back(
      {[=](double t) {
         return "free edges left: " + grouped(free[zipState(levels, t)]);
       },
       [=](double t) { return free[zipState(levels, t)]; }});
    bands.push_back(
      {[=](double t) {
         return "closed pieces: " + grouped(closed[zipState(levels, t)]);
       },
       [=](double t) { return closed[zipState(levels, t)]; }});
    // (from the first half decade of the distances, or the first level, to
    // the largest level)
    double lo = 1e300;
    if(zip.counts.size())
      lo = 0.5 * zip.first;
    else
      for(double l : levels)
        if(l > 0.) {
          lo = std::log10(l);
          break;
        }
    const double hi = zip.reach > 0. ? std::log10(zip.reach) : lo + 9.;
    return new toleranceRuler(
      x, y, w, h, lo, hi, zip.first, zip.counts,
      "nodes of free edges by the distance to the nearest other (log)", bands,
      zip.proposed, tolerance);
  }
  const DiscreteCAD_Internals::Fit &fit = r.fit;
  const std::vector<std::array<double, 6> > deviations = fit.deviations;
  const std::vector<double> rounding = fit.rounding;
  bands.push_back(
    {[=](double t) {
       return "classified faces made exact whole: " +
              grouped(fitExact(deviations, rounding, t)) + " of " +
              grouped((long)deviations.size());
     },
     [=](double t) { return fitExact(deviations, rounding, t); }});
  const double lo = fit.counts.size() ? 0.5 * fit.first :
                                        std::log10(std::max(fit.precision, 1e-16));
  return new toleranceRuler(
    x, y, w, h, lo, std::log10(fit.reach), fit.first, fit.counts,
    "classified faces by the distance to their nearest surface (log)", bands,
    fit.proposed, tolerance);
}

static std::string panelText(const DiscreteCAD_Internals::Report &r,
                             const std::string &kind, double tolerance)
{
  char t[64];
  snprintf(t, sizeof(t), "%.3g", tolerance);
  if(kind == "heal") {
    const DiscreteCAD_Internals::Zip &zip = r.zip;
    const std::size_t k = zipState(zip.levels, tolerance);
    return std::string("Within ") + t + ": " +
           counted(zip.merged[k], "node", "nodes") + " merged, " +
           grouped(zip.inserted[k]) + " inserted into free edges, " +
           grouped(zip.refused[k]) + " refused; " +
           counted(zip.free[k], "free edge", "free edges") + " left of " +
           grouped(zip.free[0]) + "; " +
           counted(zip.closed[k], "closed piece", "closed pieces") + " (" +
           grouped(zip.closed[0]) + " before), " + grouped(zip.open[k]) +
           " open";
  }
  const std::vector<int> types = fitTypes(r.fit, tolerance);
  int n[6] = {0, 0, 0, 0, 0, 0};
  for(int type : types) n[type]++;
  static const char *on[6][2] = {{"", ""},
                                 {"plane", "planes"},
                                 {"sphere", "spheres"},
                                 {"cylinder", "cylinders"},
                                 {"cone", "cones"},
                                 {"torus", "tori"}};
  std::string which;
  for(int k = 1; k < 6; k++)
    if(n[k]) which += (which.empty() ? "" : ", ") + counted(n[k], on[k][0], on[k][1]);
  return std::string("Within ") + t + ": " +
         counted((long)types.size() - n[0], "classified face",
                 "classified faces") +
         " made exact whole" + (which.empty() ? "" : " (on " + which + ")") +
         "; " + grouped(n[0]) +
         " others split where they are on analytic surfaces (up to the "
         "rounding of their coordinates), else left as triangulated";
}

static const char *panelLabel(const std::string &kind, int view)
{
  return kind == "heal" ? zipViews[view].label : fitViews[view];
}

static PViewDataList *panelData(const DiscreteCAD_Internals::Report &r,
                                const std::string &kind, int view,
                                double tolerance, const std::string &name)
{
  PViewDataList *data = new PViewDataList();
  DiscreteCAD_Internals *d = GModel::current()->getDiscreteCADInternals();
  if(d) {
    if(kind == "heal")
      zipData(r.zip, view, tolerance, d->getNodes(), data);
    else
      fitData(r.fit, view, tolerance, d->getNodes(), data);
  }
  data->setName(name);
  data->setFileName(name + ".pos");
  data->finalize();
  return data;
}
#endif

// the default values of a primitive, without its angles (the discrete CAD
// modeler makes whole solids)
static std::vector<std::string> primitiveValues(const std::string &name)
{
  std::vector<std::string> v;
  for(auto &s : scriptShapes()) {
    if(s.name != name) continue;
    for(auto &f : s.fields)
      v.push_back(f.first.compare(0, 5, "Angle") ? f.second : "");
  }
  return v;
}

// the fields of the feature chosen, laid out again (once the resize is over)
// when the width of the window changes
class fieldsScroll : public Fl_Scroll {
public:
  Fl_Timeout_Handler relayout = nullptr;
  void *data = nullptr;
  fieldsScroll(int x, int y, int w, int h) : Fl_Scroll(x, y, w, h) {}
  void resize(int x, int y, int w, int h)
  {
    const bool wider = w != this->w();
    Fl_Scroll::resize(x, y, w, h);
    if(wider && relayout) {
      Fl::remove_timeout(relayout, data);
      Fl::add_timeout(0., relayout, data);
    }
  }
};

class modelerWindow;
static modelerWindow *theModeler = nullptr;

class modelerWindow {
private:
  paletteWindow *_win;
  Fl_Button *_suppress, *_remove;
  Fl_Hold_Browser *_history;
  fieldsScroll *_fields;
  Fl_Text_Display *_script;
  Fl_Text_Buffer *_text, *_style;
  Fl_Text_Display::Style_Table_Entry _styles[6];
  std::vector<scriptFeature> _features;
  // the features of the lines of the history (the factories are not shown),
  // and the one chosen (-1 for none)
  std::vector<int> _shown;
  int _open = -1;
  // the number of features last shown (-1 before the first time)
  int _count = -1;
  // the script last shown, and the views of the items of its reports, by
  // their names (removed when the script changes)
  std::string _shownScript;
  std::map<std::string, PView *> _views;
  void _removeViews()
  {
    for(auto &v : _views) {
      auto it = std::find(PView::list.begin(), PView::list.end(), v.second);
      if(it != PView::list.end()) delete v.second;
    }
    _views.clear();
  }
  // the inputs of the fields of the feature chosen, by name
  std::vector<std::pair<std::string, Fl_Widget *> > _inputs;

  static void _close_cb(Fl_Widget *w, void *data)
  {
    ((modelerWindow *)data)->_win->hide();
  }
  static void _relayout_cb(void *data) { ((modelerWindow *)data)->_showFields(); }
  // the next commands made with the discrete CAD modeler, if the script
  // last set another factory
  void _discreteFactory()
  {
    std::string f = scriptFile();
    std::string factory = "Built-in";
    for(auto &ft : scriptFeatures(f.size() ? readScript(f) : ""))
      if(ft.kind == "factory" && !ft.suppressed)
        factory = ft.label.substr(ft.label.find(' ') + 1);
    if(factory != "Discrete") scriptSetFactory("Discrete", f);
  }
  // the model drawn again, and the feature just added chosen (see update())
  void _added()
  {
    if(!scriptLastCommandAdded()) return;
    FlGui::instance()->resetVisibility();
    GModel::current()->setSelection(0);
    SetBoundingBox();
    drawContext::global()->draw();
    update();
  }
  // a tool of the registry (booleans, fillets: on the entities chosen in the
  // graphic window), run as the modules run it
  static void _tool_cb(Fl_Widget *w, void *data)
  {
    const actionItem *item = FindItem((const char *)data);
    if(!item) return;
    theModeler->_discreteFactory();
    runItem(*item);
  }
  // a primitive, with its default values (to change in its fields)
  static void _primitive_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = theModeler;
    m->_discreteFactory();
    const std::string name = (const char *)data;
    if(scriptAddShape(name, primitiveValues(name), scriptFile())) m->_added();
  }
  // the triangulations of a mesh file, as read
  static void _load_cb(Fl_Widget *w, void *data)
  {
    if(!fileChooser(FILE_CHOOSER_SINGLE, "Load triangulations",
                    "STL Surface\t*.stl\nGmsh MSH\t*.msh\nWavefront OBJ\t*.obj\n"
                    "PLY\t*.ply\nOFF\t*.off\nVTK\t*.vtk\nINRIA Medit\t*.mesh"))
      return;
    modelerWindow *m = theModeler;
    m->_discreteFactory();
    // (its path relative to the script, if it is in the directory of the
    // script)
    std::string file = fileChooserGetName(1);
    const std::string dir = SplitFileName(GModel::current()->getFileName())[0];
    if(dir.size() && file.compare(0, dir.size(), dir) == 0)
      file = file.substr(dir.size());
    scriptImportTriangulations(scriptFile(), file);
    m->_added();
  }
  static void _heal_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = theModeler;
    m->_discreteFactory();
    scriptHealShapes(scriptFile());
    m->_added();
  }
  static void _classify_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = theModeler;
    m->_discreteFactory();
    scriptClassifySurfaces(scriptFile(), "40 * Pi / 180", "");
    m->_added();
  }
  static void _recognize_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = theModeler;
    m->_discreteFactory();
    scriptRecognizeShapes(scriptFile());
    m->_added();
  }
  static void _history_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    int line = m->_history->value();
    const int open = line > 0 ? m->_shown[line - 1] : -1;
#if defined(HAVE_DISCRETECAD)
    if(open != m->_open) m->_tolerance = -1.;
#endif
    m->_open = open;
    m->_showFields();
    m->_mark();
  }
#if defined(HAVE_DISCRETECAD)
  // the check buttons of the items of the report shown, their views' names
  // and their indices in the report
  std::vector<std::pair<Fl_Widget *, std::pair<std::string, std::size_t> > >
    _items;
  static void _item_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    for(auto &it : m->_items) {
      if(it.first != w) continue;
      const std::string &name = it.second.first;
      auto v = m->_views.find(name);
      if(((Fl_Check_Button *)w)->value()) {
        const DiscreteCAD_Internals::Report *r =
          stepReport(m->_features, m->_open);
        if(v == m->_views.end() && r && it.second.second < r->items.size()) {
          PView *view = reportView(name, r->items[it.second.second]);
          if(view) m->_views[name] = view;
        }
      }
      else if(v != m->_views.end()) {
        auto l = std::find(PView::list.begin(), PView::list.end(), v->second);
        if(l != PView::list.end()) delete v->second;
        m->_views.erase(v);
      }
      FlGui::instance()->updateViews(true);
      drawContext::global()->draw();
      return;
    }
  }
  // the ruler of the tolerance of heal or recognize, what is done within
  // the tolerance at its cursor, the check buttons of the views of what is
  // done (with their kinds), and that tolerance (-1: the one used)
  toleranceRuler *_ruler = nullptr;
  Fl_Box *_panelText = nullptr;
  std::vector<std::pair<Fl_Widget *, int> > _panelItems;
  double _tolerance = -1.;
  std::string _panelName(int kind) const
  {
    return _features[_open].label + ": " +
           panelLabel(_features[_open].kind, kind);
  }
  static void _ruler_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    m->_tolerance = m->_ruler->value();
    const DiscreteCAD_Internals::Report *r = stepReport(m->_features, m->_open);
    if(r && m->_panelText) {
      m->_panelText->copy_label(
        panelText(*r, m->_features[m->_open].kind, m->_tolerance).c_str());
      m->_panelText->redraw();
    }
    // (the views follow the cursor dragged a little later)
    Fl::remove_timeout(_panelViews_cb, m);
    if(m->_ruler->dragged())
      Fl::add_timeout(0.15, _panelViews_cb, m);
    else
      _panelViews_cb(m);
  }
  // the views of what is done shown, within the tolerance at the cursor
  static void _panelViews_cb(void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    const DiscreteCAD_Internals::Report *r = stepReport(m->_features, m->_open);
    if(!r) return;
    const std::string &kind = m->_features[m->_open].kind;
    bool changed = false;
    for(int k = 0; k < 6; k++) {
      auto v = m->_views.find(m->_panelName(k));
      if(v == m->_views.end() ||
         std::find(PView::list.begin(), PView::list.end(), v->second) ==
           PView::list.end())
        continue;
      PViewData *old = v->second->getData();
      v->second->setData(panelData(*r, kind, k, m->_tolerance, v->first));
      delete old;
      v->second->setChanged(true);
      changed = true;
    }
    if(changed) drawContext::global()->draw();
  }
  static void _panelItem_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    for(auto &it : m->_panelItems) {
      if(it.first != w) continue;
      const std::string name = m->_panelName(it.second);
      auto v = m->_views.find(name);
      if(((Fl_Check_Button *)w)->value()) {
        const DiscreteCAD_Internals::Report *r =
          stepReport(m->_features, m->_open);
        if(v == m->_views.end() && r)
          m->_views[name] = colored(new PView(panelData(
            *r, m->_features[m->_open].kind, it.second, m->_tolerance, name)));
      }
      else if(v != m->_views.end()) {
        auto l = std::find(PView::list.begin(), PView::list.end(), v->second);
        if(l != PView::list.end()) delete v->second;
        m->_views.erase(v);
      }
      FlGui::instance()->updateViews(true);
      drawContext::global()->draw();
      return;
    }
  }
  // heal or recognize within the tolerance at the cursor: its field set
  static void _apply_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    if(!(m->_tolerance > 0.)) return;
    char s[64];
    snprintf(s, sizeof(s), "%.3g", m->_tolerance);
    m->_edit("set", "Tolerance", s);
  }
#endif
  static void _field_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    for(auto &in : m->_inputs) {
      if(in.second != w) continue;
      std::string value =
        dynamic_cast<Fl_Check_Button *>(w) ?
          (((Fl_Check_Button *)w)->value() ? "1" : "0") :
          std::string(((Fl_Input *)w)->value());
      m->_edit("set", in.first, value);
      return;
    }
  }
  static void _suppress_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    if(m->_open < 0 || m->_open >= (int)m->_features.size()) return;
    m->_edit(m->_features[m->_open].suppressed ? "restore" : "suppress");
  }
  static void _remove_cb(Fl_Widget *w, void *data)
  {
    modelerWindow *m = (modelerWindow *)data;
    if(m->_open < 0) return;
    m->_edit("remove");
  }
  static void _edit_cb(Fl_Widget *w, void *data)
  {
    std::string f = scriptFile();
    if(f.size()) editFile(f);
  }
  // the feature chosen changed in the script, written again then read again
  void _edit(const std::string &op, const std::string &field = "",
             const std::string &value = "")
  {
    std::string f = scriptFile();
    if(f.empty() || _open < 0) return;
    std::string script = readScript(f), out = script;
    if(op == "set") out = scriptSetFeatureField(script, _open, field, value);
    else if(op == "suppress") out = scriptSuppressFeature(script, _open, true);
    else if(op == "restore") out = scriptSuppressFeature(script, _open, false);
    else if(op == "remove") out = scriptRemoveFeature(script, _open);
    if(out == script) return;
    FILE *fp = Fopen(f.c_str(), "wb");
    if(!fp) {
      Msg::Error("Could not write '%s'", f.c_str());
      return;
    }
    fwrite(out.data(), 1, out.size(), fp);
    fclose(fp);
    if(op == "remove") _open = -1;
    // (read again as the reload of the script does; updateModeler() then
    // shows it)
    const actionItem *reload = FindItem("script_reload");
    if(reload) runItem(*reload);
    else update();
  }
  // the fields of the feature chosen
  void _showFields()
  {
#if defined(HAVE_DISCRETECAD)
    Fl::remove_timeout(_panelViews_cb, this);
    _ruler = nullptr;
    _panelText = nullptr;
    _panelItems.clear();
#endif
    _fields->clear();
    _inputs.clear();
    _fields->begin();
    int x = _fields->x() + WB, y = _fields->y() + WB / 2;
    int w = _fields->w() - 2 * WB - Fl::scrollbar_size();
    int lw = w / 2;
    bool editable = _open >= 0 && _open < (int)_features.size() &&
                    _features[_open].kind != "text";
    if(editable) {
      const scriptFeature &ft = _features[_open];
      for(auto &f : ft.fields) {
        if(ft.kind == "shape" && !f.first.compare(0, 5, "Angle") &&
           f.second.find_first_not_of(" \t") == std::string::npos)
          continue;
        Fl_Widget *in;
        if(f.first.compare(0, 7, "Delete ") == 0) {
          Fl_Check_Button *c = new Fl_Check_Button(x + lw, y, w - lw, BH);
          c->value(f.second == "1");
          in = c;
        }
        else {
          Fl_Input *i = new Fl_Input(x + lw, y, w - lw, BH);
          i->value(f.second.c_str());
          i->when(FL_WHEN_ENTER_KEY | FL_WHEN_RELEASE);
          in = i;
        }
        in->copy_label(f.first.c_str());
        if(const char *help = emptyField(ft, f.first)) in->tooltip(help);
        in->align(FL_ALIGN_LEFT);
        in->callback(_field_cb, this);
        _inputs.push_back({f.first, in});
        y += BH + WB / 2;
      }
#if defined(HAVE_DISCRETECAD)
      // (what a step of the import of triangulations did, and the things it
      // found or changed, each shown in a view when checked)
      const DiscreteCAD_Internals::Report *report = stepReport(_features, _open);
      if(report && hasPanel(*report, ft.kind)) {
        // (the ruler of the tolerance of heal or recognize, what is done
        // within the tolerance at its cursor, and its views)
        const bool heal = ft.kind == "heal";
        if(!(_tolerance > 0.)) _tolerance = panelUsed(*report, ft.kind);
        _ruler = panelRuler(*report, ft.kind, x, y + WB / 2, w,
                            (heal ? 11 : 9) * FL_NORMAL_SIZE, _tolerance);
        _ruler->callback(_ruler_cb, this);
        _ruler->tooltip(
          heal ?
            "The tolerance of the zipping of the cracks, at the cursor (drag "
            "it, or move it with Left and Right; Home: the one proposed): the "
            "free edges left and the closed pieces as it grows, and the nodes "
            "of the free edges by their distance to the nearest other free "
            "edge (the tolerance is proposed between the cracks and the gaps "
            "between parts)" :
            "The tolerance of the analytic surfaces, at the cursor (drag it, "
            "or move it with Left and Right; Home: the one proposed): the "
            "classified faces made exact whole as it grows, and the classified "
            "faces by the distance to the nearest plane, sphere, cylinder, "
            "cone or torus fitted to them (the tolerance is proposed between "
            "the faces on analytic surfaces and those only near them)");
        _tolerance = _ruler->value();
        y += _ruler->h() + WB;
        fl_font(FL_HELVETICA, FL_NORMAL_SIZE);
        _panelText = new Fl_Box(x, y, w, 3 * fl_height() + WB / 2);
        _panelText->copy_label(panelText(*report, ft.kind, _tolerance).c_str());
        _panelText->align(FL_ALIGN_LEFT | FL_ALIGN_TOP | FL_ALIGN_INSIDE |
                          FL_ALIGN_WRAP);
        y += _panelText->h();
        Fl_Button *apply = new Fl_Button(x, y, 8 * FL_NORMAL_SIZE, BH, "Apply");
        apply->tooltip(heal ? "Heal within the tolerance at the cursor (its "
                              "field set in the script, read again)" :
                              "Recognize within the tolerance at the cursor "
                              "(its field set in the script, read again)");
        apply->callback(_apply_cb, this);
        y += BH + WB / 2;
        _panelItems.clear();
        for(int k = 0; k < 6; k++) {
          Fl_Check_Button *c =
            new Fl_Check_Button(x, y, w, BH, panelLabel(ft.kind, k));
          c->tooltip("Show them in a view, within the tolerance at the cursor");
          c->value(_views.count(_panelName(k)) ? 1 : 0);
          c->callback(_panelItem_cb, this);
          _panelItems.push_back({c, k});
          y += BH;
        }
        y += WB;
      }
      if(report) {
        fl_font(FL_HELVETICA, FL_NORMAL_SIZE);
        int rw = w, rh = 0;
        fl_measure(report->text.c_str(), rw, rh);
        Fl_Box *b = new Fl_Box(x, y + WB / 2, w, rh + WB);
        b->copy_label(report->text.c_str());
        b->align(FL_ALIGN_LEFT | FL_ALIGN_TOP | FL_ALIGN_INSIDE |
                 FL_ALIGN_WRAP);
        b->tooltip("What the step did, when the script was last read");
        y += rh + 2 * WB;
        _items.clear();
        for(std::size_t i = 0; i < report->items.size(); i++) {
          const DiscreteCAD_Internals::ReportItem &item = report->items[i];
          const std::string name = _features[_open].label + ": " + item.label;
          Fl_Check_Button *c = new Fl_Check_Button(x, y, w, BH);
          c->copy_label(item.label.c_str());
          c->tooltip("Show them in a view");
          c->value(_views.count(name) ? 1 : 0);
          c->callback(_item_cb, this);
          _items.push_back({c, {name, i}});
          y += BH;
        }
      }
#endif
    }
    else {
      Fl_Box *b = new Fl_Box(x, y, w, BH,
                             _open >= 0 ? "Script, edited as text" :
                                          "Choose a feature in the history");
      b->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
      b->labelcolor(FL_INACTIVE_COLOR);
    }
    _fields->end();
    _fields->redraw();
    bool chosen = _open >= 0 && _open < (int)_features.size();
    if(chosen) {
      _suppress->label(_features[_open].suppressed ? "Restore" : "Suppress");
      _suppress->activate();
      _remove->activate();
    }
    else {
      _suppress->label("Suppress");
      _suppress->deactivate();
      _remove->deactivate();
    }
    _suppress->redraw();
  }
  // the feature chosen marked in the script
  void _mark()
  {
    if(_open >= 0 && _open < (int)_features.size()) {
      const scriptFeature &f = _features[_open];
      _text->highlight((int)f.begin, (int)f.end);
      _script->insert_position((int)f.begin);
      _script->show_insert_position();
    }
    else
      _text->unhighlight();
    _script->redraw();
  }

public:
  modelerWindow()
  {
    int width = 40 * FL_NORMAL_SIZE, height = 52 * FL_NORMAL_SIZE;
    Fl_Group::current(nullptr);
    _win = new paletteWindow(width, height,
                             CTX::instance()->nonModalWindows ? true : false,
                             "Discrete modeler");
    _win->box(GMSH_WINDOW_BOX);
    _win->callback(_close_cb, this);
    // the tools, in rows of buttons: primitives, the steps of the import of
    // triangulations, and the operations of the registry (on the entities
    // chosen in the graphic window)
    struct tool {
      const char *label;
      Fl_Callback *cb;
      const char *data, *help;
    };
    static const char *rows[3] = {"Primitives", "Triangulations",
                                  "Operations"};
    static const tool tools[3][5] = {
      {{"Box", _primitive_cb, "add_box", "Add a box"},
       {"Sphere", _primitive_cb, "add_sphere", "Add a sphere"},
       {"Cylinder", _primitive_cb, "add_cylinder", "Add a cylinder"},
       {"Cone", _primitive_cb, "add_cone", "Add a cone"},
       {"Torus", _primitive_cb, "add_torus", "Add a torus"}},
      {{"Load...", _load_cb, nullptr,
        "Load the triangulations of a mesh file (STL, MSH, OBJ, PLY, OFF, "
        "VTK, MESH), as they are"},
       {"Heal", _heal_cb, nullptr,
        "Remove the degenerate and duplicated triangles of the "
        "triangulations, orient them, find the open pieces bounding volumes "
        "and close those that close within the tolerance"},
       {"Classify", _classify_cb, nullptr,
        "Split the triangulations into faces where their normals turn, with "
        "their curves and the volumes they bound"},
       {"Recognize", _recognize_cb, nullptr,
        "Find the planes, spheres, cylinders, cones and tori of the "
        "classified faces, made exact, smooth faces split where they leave "
        "one"},
       {nullptr, nullptr, nullptr, nullptr}},
      {{"Union", _tool_cb, "boolean_union", nullptr},
       {"Cut", _tool_cb, "boolean_difference", nullptr},
       {"Common", _tool_cb, "boolean_intersection", nullptr},
       {"Fillet", _tool_cb, "fillet", nullptr},
       {nullptr, nullptr, nullptr, nullptr}}};
    // (each row under its name, its buttons sharing the width of the window:
    // docked, the dock gives it the width of the other tools)
    int y = WB / 2;
    const int bw = (width - 6 * WB) / 5;
    for(int r = 0; r < 3; r++) {
      Fl_Box *label = new Fl_Box(WB, y, width - 2 * WB, FL_NORMAL_SIZE + WB, rows[r]);
      label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
      label->labelfont(FL_BOLD);
      y += label->h();
      Fl_Group *row = new Fl_Group(WB, y, width - 2 * WB, BH);
      for(int i = 0; i < 5 && tools[r][i].label; i++) {
        Fl_Button *b = new Fl_Button(WB + i * (bw + WB), y, bw, BH,
                                     tools[r][i].label);
        b->callback(tools[r][i].cb, (void *)tools[r][i].data);
        if(tools[r][i].cb == _tool_cb) {
          const actionItem *item = FindItem(tools[r][i].data);
          if(item && item->help.size()) b->copy_tooltip(item->help.c_str());
          if(!item) b->deactivate();
        }
        else
          b->tooltip(tools[r][i].help);
      }
      row->end();
      y += BH + WB / 2;
    }
    y += WB / 2;
    // the history, the fields of the feature chosen and its buttons, and the
    // script, in a tile
    int th = height - y - WB;
    Fl_Tile *tile = new Fl_Tile(WB, y, width - 2 * WB, th);
    int hh = th * 20 / 100, fh = th * 48 / 100;
    _history = new Fl_Hold_Browser(WB, y, width - 2 * WB, hh);
    _history->callback(_history_cb, this);
    _history->tooltip("The history of the model: its features, as its script "
                      "makes them");
    Fl_Group *middle = new Fl_Group(WB, y + hh, width - 2 * WB, fh);
    _fields = new fieldsScroll(WB, y + hh, width - 2 * WB, fh - BH - WB);
    _fields->type(Fl_Scroll::VERTICAL);
    _fields->relayout = _relayout_cb;
    _fields->data = this;
    _fields->end();
    int by = y + hh + fh - BH, bw2 = 8 * FL_NORMAL_SIZE;
    _suppress = new Fl_Button(WB, by, bw2, BH, "Suppress");
    _suppress->tooltip("Comment out its lines in the script, or restore them");
    _suppress->callback(_suppress_cb, this);
    _remove = new Fl_Button(2 * WB + bw2, by, bw2, BH, "Remove");
    _remove->tooltip("Remove it from the script");
    _remove->callback(_remove_cb, this);
    Fl_Box *space = new Fl_Box(3 * WB + 2 * bw2, by, width - 6 * WB - 3 * bw2, BH);
    Fl_Button *edit = new Fl_Button(width - 2 * WB - bw2, by, bw2, BH, "Edit...");
    edit->tooltip("Edit the script");
    edit->callback(_edit_cb);
    middle->resizable(_fields);
    (void)space;
    middle->end();
    _text = new Fl_Text_Buffer();
    _style = new Fl_Text_Buffer();
    _script = new Fl_Text_Display(WB, y + hh + fh, width - 2 * WB, th - hh - fh);
    _script->buffer(_text);
    tile->end();
    _win->resizable(tile);
    _win->sizeRange(TW, y + 20 * FL_NORMAL_SIZE);
    _win->end();
    centerWindow(_win);
    colors();
  }
  paletteWindow *win() const { return _win; }
  // the colors of the script, those of the editor (see editorWindow.cpp)
  void colors()
  {
#if defined(WIN32)
    Fl_Font font = FL_COURIER, bold = FL_COURIER_BOLD;
#else
    Fl_Font font = FL_SCREEN, bold = FL_SCREEN_BOLD;
#endif
    Fl_Fontsize size = FL_NORMAL_SIZE - 1;
    bool dark = CTX::instance()->guiDark;
    Fl_Color comment =
      dark ? fl_rgb_color(0x6a, 0x99, 0x55) : fl_rgb_color(0x00, 0x80, 0x00);
    Fl_Color string =
      dark ? fl_rgb_color(0xce, 0x91, 0x78) : fl_rgb_color(0xa3, 0x15, 0x15);
    Fl_Color number =
      dark ? fl_rgb_color(0xb5, 0xce, 0xa8) : fl_rgb_color(0x09, 0x86, 0x58);
    Fl_Color word =
      dark ? fl_rgb_color(0x56, 0x9c, 0xd6) : fl_rgb_color(0x00, 0x50, 0xc0);
    Fl_Color option =
      dark ? fl_rgb_color(0xc5, 0x86, 0xc0) : fl_rgb_color(0x8a, 0x3f, 0xb0);
    Fl_Text_Display::Style_Table_Entry styles[6] = {
      {FL_FOREGROUND_COLOR, font, size}, {comment, font, size},
      {string, font, size},              {number, font, size},
      {word, bold, size},                {option, font, size}};
    for(int i = 0; i < 6; i++) _styles[i] = styles[i];
    _script->highlight_data(_style, _styles, 6, 'A', nullptr, nullptr);
    _script->textfont(font);
    _script->textsize(size);
    _script->color(FL_BACKGROUND2_COLOR);
    _script->textcolor(FL_FOREGROUND_COLOR);
    _script->redraw();
  }
  // the history and the script read again
  void update()
  {
    std::string f = scriptFile();
    std::string script = f.size() ? readScript(f) : "";
    _features = scriptFeatures(script);
    if(_open >= (int)_features.size()) _open = -1;
    // (the views of the reports of another script, or of another reading of
    // it, removed)
    if(script != _shownScript) {
      _removeViews();
      _shownScript = script;
#if defined(HAVE_DISCRETECAD)
      _tolerance = -1.;
#endif
    }
    // (a command added to the script, by the tools of the window or by the
    // operations on the entities chosen in the graphic window: chosen)
    if(_count >= 0 && (int)_features.size() > _count)
      _open = (int)_features.size() - 1;
    _count = (int)_features.size();
    // the history
    _history->clear();
    _shown.clear();
    int chosen = 0;
    for(std::size_t i = 0; i < _features.size(); i++) {
      const scriptFeature &ft = _features[i];
      if(ft.kind == "factory") continue;
      std::string line;
      if(ft.suppressed) line += "@C" + std::to_string(FL_INACTIVE_COLOR) + "@-";
      if(ft.kind == "text")
        line += "@f@C" + std::to_string(FL_INACTIVE_COLOR) + "@." + ft.label;
      else {
        line += "@b@." + ft.label;
        std::string s = summary(ft);
        if(s.size()) line += "   " + s;
      }
      _history->add(line.c_str());
      _shown.push_back((int)i);
      if((int)i == _open) chosen = (int)_shown.size();
    }
    _history->value(chosen);
    // the script, in its colors
    _text->text(script.c_str());
    std::string styles = GetScriptStyles(f, script);
    _style->text(styles.c_str());
    _showFields();
    _mark();
    _win->redraw();
  }
  void show()
  {
    update();
    _win->show();
  }
  // (docked or on the desktop)
  bool shown() { return _win->isOpen(); }
};

void showModeler()
{
  if(!theModeler)
    theModeler = new modelerWindow();
  else
    theModeler->colors();
  // (made after the GUI, and kept when a new GUI is made)
  FlGui::instance()->addToolWindow(theModeler->win(), "discrete_modeler");
  theModeler->show();
}

void updateModeler()
{
  if(theModeler && theModeler->shown()) theModeler->update();
}
