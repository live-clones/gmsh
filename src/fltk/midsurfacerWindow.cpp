// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include "midsurfacerWindow.h"
#include "gmsh.h"

#if defined(HAVE_MIDSURFACER)

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#include <FL/Fl_Box.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Scroll.H>
#include <functional>
#include "FlGui.h"
#include "plateSolverWindow.h"
#include "paletteWindow.h"
#include "graphicWindow.h"
#include "drawContext.h"
#include "GModel.h"
#include "GModelIO_OCC.h"
#include "GFace.h"
#include "GRegion.h"
#include "MTriangle.h"
#include "Context.h"
#include "Options.h"
#include "GmshDefines.h"
#include "GmshMessage.h"
#include "PView.h"
#include "PViewDataList.h"
#include "PViewOptions.h"
// (the window is a front end of the module: it calls its stages one at a
// time, through its internal headers)
#include "core/MatCollapse.h"
#include "core/MatShellTopology.h"
#include "pipeline/MatTypes.h"
#include "pipeline/MatSession.h"
#include "io/MatMesh.h"
#include "extension/MatExtension.h"
#include "model/MatModel.h"
#include "mesh/MatSpecification.h"
#include "mesh/MatThickness.h"
#include "mesh/MatMeshDriver.h"
#include "midsurface/MatMidSurface.h"
#include "app/MatRun.h"
#include "fileDialogs.h"

namespace {
const char *const stageName[midsurfacerWindow::NumStages] = {
  "skin", "raw", "filtered", "extended", "mesh"};

std::string text(const char *fmt, ...)
{
  char buffer[1024];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buffer, sizeof(buffer), fmt, args);
  va_end(args);
  return buffer;
}

// the faces of the model, those with triangles, and their triangles
void countSkin(GModel *model, std::size_t &faces, std::size_t &meshed,
               std::size_t &triangles)
{
  faces = meshed = triangles = 0;
  for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
    faces++;
    if(!(*it)->triangles.empty()) meshed++;
    triangles += (*it)->triangles.size();
  }
}

// The surfaces of separate solids already form their exterior skin. For an
// assembly in contact, a complete surface mesh can still include interfaces:
// distinct CAD faces may occupy the same place before OCC fragmentation.
// This query does not change the CAD or its mesh.
std::string assemblySkinPreparation(GModel *model)
{
  for(auto face = model->firstFace(); face != model->lastFace(); ++face)
    if((*face)->regions().size() >= 2)
      return text("internal interface on surface %d", (*face)->tag());
  if(!model->getOCCInternals() || model->getNumRegions() < 2) return {};

  struct Solid {
    int tag;
    std::array<double, 6> box;
  };
  std::vector<Solid> solids;
  for(auto region = model->firstRegion(); region != model->lastRegion(); ++region) {
    Solid solid;
    solid.tag = (*region)->tag();
    SBoundingBox3d box = (*region)->bounds();
    if(box.empty())
      throw std::runtime_error(text("Could not bound volume %d", solid.tag));
    for(int k = 0; k < 3; ++k) {
      solid.box[k] = box.min()[k];
      solid.box[k + 3] = box.max()[k];
    }
    solids.push_back(solid);
  }
  std::sort(solids.begin(), solids.end(), [](const Solid &a, const Solid &b) {
    return a.box[0] < b.box[0];
  });
  const double tolerance = std::max(CTX::instance()->geom.tolerance,
                                    CTX::instance()->geom.toleranceBoolean);
  for(std::size_t i = 0; i < solids.size(); ++i) {
    const auto &a = solids[i];
    for(std::size_t j = i + 1; j < solids.size(); ++j) {
      const auto &b = solids[j];
      if(b.box[0] > a.box[3] + tolerance) break;
      if(b.box[1] > a.box[4] + tolerance || a.box[1] > b.box[4] + tolerance ||
         b.box[2] > a.box[5] + tolerance || a.box[2] > b.box[5] + tolerance)
        continue;
      double distance = -1., x1, y1, z1, x2, y2, z2;
      const bool found = model->getOCCInternals()->getDistance(
        3, a.tag, 3, b.tag, distance, x1, y1, z1, x2, y2, z2);
      if(!found || !std::isfinite(distance) || distance < 0.)
        throw std::runtime_error(text("Could not check the separation of volumes %d and %d",
                                      a.tag, b.tag));
      // OCC gives zero also for intersecting or contained solids. Their
      // skins are not the exterior boundary of the union either.
      if(distance <= tolerance)
        return text("volumes %d and %d touch or overlap (distance %g)",
                    a.tag, b.tag, distance);
    }
  }
  return {};
}

void run_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->run((int)(intptr_t)data); }

// With the wing branches removed whole the mid-sheets end on the lines where
// the wings were attached, and a positive threshold would notch these lines:
// ticking the box sets the threshold to 0, unticking it puts it back.
void branches_cb(Fl_Widget *w, void *data)
{
  static double before = .21;
  midsurfacerWindow *m = FlGui::instance()->midsurfacer;
  if(m->branches->value()) {
    if(m->threshold->value() > 0.) before = m->threshold->value();
    m->threshold->value(0.);
    m->angle->activate();
    m->protectWalls->activate();
  }
  else {
    if(m->threshold->value() == 0.) m->threshold->value(before);
    m->angle->deactivate();
    m->protectWalls->deactivate();
  }
  m->update();
}

void update_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->update(); }

void angles_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->showAngles(); }

void select_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->selectBranch(); }

void extend_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->extend(); }

void reset_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->resetExtension(); }

void save_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->save(); }

void mesh_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->meshMidSurface(); }

void thickness_cb(Fl_Widget *w, void *data)
{
  midsurfacerWindow *m = FlGui::instance()->midsurfacer;
  m->display(midsurfacerWindow::Extension, false);
  m->display(midsurfacerWindow::Mesh, true);
}

bool inList(const GModel *m)
{
  return m && std::find(GModel::list.begin(), GModel::list.end(), m) != GModel::list.end();
}

// the value of the field of an option (a box: 0 or 1, a choice: its index)
double fieldValue(const Fl_Widget *w)
{
  if(auto *v = dynamic_cast<const Fl_Value_Input *>(w)) return v->value();
  if(auto *c = dynamic_cast<const Fl_Choice *>(w)) return c->value();
  if(auto *b = dynamic_cast<const Fl_Check_Button *>(w)) return b->value();
  return 0.;
}

void setFieldValue(Fl_Widget *w, double value)
{
  if(auto *v = dynamic_cast<Fl_Value_Input *>(w)) v->value(value);
  else if(auto *c = dynamic_cast<Fl_Choice *>(w)) c->value((int)value);
  else if(auto *b = dynamic_cast<Fl_Check_Button *>(w)) b->value((int)value);
}

// The mesh of the skin, the classification of the tetrahedra and the mesh of
// the mid-surface on every core, unless General.NumThreads asks for another
// number of threads than the default one (0 is every core for Gmsh as well).
struct EveryCore {
  const int saved = CTX::instance()->numThreads;
  EveryCore()
  {
    if(saved == 1) CTX::instance()->numThreads = 0;
  }
  ~EveryCore() { CTX::instance()->numThreads = saved; }
};

// a view of a mesh with one value per node
PView *nodeView(const std::vector<double> &xyz, const std::vector<std::size_t> &triangles,
                const std::vector<double> &values, const std::string &name)
{
  PViewDataList *data = new PViewDataList();
  for(std::size_t t = 0; t + 2 < triangles.size(); t += 3) {
    double v[3];
    bool known = true;
    for(int k = 0; k < 3; k++) {
      v[k] = values[triangles[t + k]];
      known = known && std::isfinite(v[k]);
    }
    if(!known) continue;
    std::vector<double> *list = data->incrementList(1, TYPE_TRI);
    for(int component = 0; component < 3; component++)
      for(int corner = 0; corner < 3; corner++)
        list->push_back(xyz[3 * triangles[t + corner] + component]);
    list->insert(list->end(), {v[0], v[1], v[2]});
  }
  data->setName(name);
  data->setFileName(name + ".pos");
  data->finalize();
  PView *view = new PView(data);
  view->getOptions()->visible = 0;
  return view;
}

// a view of a mesh, with one value per triangle
PView *meshView(const matgmsh::Mesh &mesh, const std::string &name,
                const std::function<double(std::size_t)> &value,
                const std::function<bool(std::size_t)> &shown = nullptr)
{
  PViewDataList *data = new PViewDataList();
  for(std::size_t t = 0; t < mesh.triangles.size() / 3; t++) {
    if(shown && !shown(t)) continue;
    std::vector<double> *values = data->incrementList(1, TYPE_TRI);
    for(int component = 0; component < 3; component++)
      for(int corner = 0; corner < 3; corner++)
        values->push_back(
          mesh.xyz[3 * mesh.triangles[3 * t + corner] + component]);
    const double v = value(t);
    values->insert(values->end(), {v, v, v});
  }
  data->setName(name);
  data->setFileName(name + ".pos");
  data->finalize();
  PView *view = new PView(data);
  view->getOptions()->visible = 0;
  return view;
}

// The mesh a view shows, for the display only: the triangles shown (all if
// null), and above a million of them, coarser: each node replaced by the first
// node of its cell in a grid of cells of `cell' (a quarter of the thickness),
// the triangles left without area or found twice left out, the others with
// their branch and parent. A view holds twelve doubles per triangle and its
// drawing as many numbers again: at the resolution of the skin (a tenth of
// the thickness) the raw MAT of a large part, 61 million triangles, took some
// 10 GB in one view; on that grid it looks the same.
const matgmsh::Mesh &displayed(const matgmsh::Mesh &mesh, double cell,
                                      matgmsh::Mesh &coarse,
                                      const std::function<bool(std::size_t)> &shown = nullptr)
{
  const std::size_t nt = mesh.triangles.size() / 3, nodes = mesh.xyz.size() / 3;
  std::size_t count = nt;
  if(shown) {
    count = 0;
    for(std::size_t t = 0; t < nt; ++t) count += shown(t);
  }
  if(count <= 1000000 || !(cell > 0.)) {
    if(!shown) return mesh;
    cell = 0.; // (the triangles shown, as they are)
  }
  std::vector<int> index(nodes, -1); // the node of the coarse mesh of each node
  coarse = matgmsh::Mesh{};
  if(cell > 0.) {
    std::vector<std::pair<std::array<std::int64_t, 3>, int> > cells(nodes);
    for(std::size_t n = 0; n < nodes; ++n) {
      std::array<std::int64_t, 3> c;
      for(int k = 0; k < 3; ++k) c[k] = (std::int64_t)std::floor(mesh.xyz[3 * n + k] / cell);
      cells[n] = {c, int(n)};
    }
    std::sort(cells.begin(), cells.end());
    for(std::size_t i = 0; i < nodes; ++i) {
      if(!i || cells[i].first != cells[i - 1].first) {
        const std::size_t n = std::size_t(cells[i].second);
        coarse.xyz.insert(coarse.xyz.end(), {mesh.xyz[3 * n], mesh.xyz[3 * n + 1], mesh.xyz[3 * n + 2]});
      }
      index[cells[i].second] = int(coarse.xyz.size() / 3) - 1;
    }
  }
  else {
    coarse.xyz = mesh.xyz;
    for(std::size_t n = 0; n < nodes; ++n) index[n] = int(n);
  }
  // (sorted nodes, triangle): the first triangle on given nodes kept
  std::vector<std::pair<std::array<int, 3>, std::size_t> > kept;
  kept.reserve(count);
  for(std::size_t t = 0; t < nt; ++t) {
    if(shown && !shown(t)) continue;
    std::array<int, 3> v = {index[mesh.triangles[3 * t]], index[mesh.triangles[3 * t + 1]],
                            index[mesh.triangles[3 * t + 2]]};
    if(v[0] == v[1] || v[1] == v[2] || v[2] == v[0]) continue;
    std::sort(v.begin(), v.end());
    kept.push_back({v, t});
  }
  std::sort(kept.begin(), kept.end());
  for(std::size_t i = 0; i < kept.size(); ++i) {
    if(i && kept[i].first == kept[i - 1].first) continue;
    const std::size_t t = kept[i].second;
    for(int k = 0; k < 3; ++k) coarse.triangles.push_back(index[mesh.triangles[3 * t + k]]);
    coarse.branch.push_back(t < mesh.branch.size() ? mesh.branch[t] : 0);
    coarse.parent.push_back(t < mesh.parent.size() ? mesh.parent[t] : -1);
  }
  if(cell > 0.)
    Msg::Info("Midsurfacer: %zu triangles shown as %zu (nodes on a grid of %g)", count,
              coarse.triangles.size() / 3, cell);
  return coarse;
}

void display_cb(Fl_Widget *w, void *data)
{ FlGui::instance()->midsurfacer->display((int)(intptr_t)data, true); }
} // namespace

struct midsurfacerWindow::State {
  matgmsh::Session session;
  // what the stages kept were computed with: the model and its stamps, the
  // thickness and the parameters of the filter
  GModel *model = nullptr;
  modelStamps stamps;
  int branches = -1, filter = -1, recover = -1;
  bool protectWalls = false;
  double thickness = 0., threshold = -1., angle = -1.;
  // the view of each stage: its tag, and its data, to tell it from a view
  // that took the tag since
  int tag[NumViews];
  PViewData *data[NumViews];
  // the warnings of the stages already said for this raw MAT
  std::set<std::string> said;
  // the MAT shown in the list (the filtered one, or the extended one), its
  // branches as listed and the one selected
  matgmsh::Mesh work;
  matgmsh::MidSurfaceData workData; // (what it carries besides its mesh)
  bool hasWork = false, extended = false;
  matgmsh::RunOptions extensionOptions;
  std::vector<matgmsh::BranchPlane> planes;
  int selected = -1;
  // the filtered MAT as the extension prepared it (see prepareMidSurface):
  // the local thickness is read on it
  matgmsh::Mesh prepared;
  // the mid-surface in a discrete model of its own, and its mesh; of a mesh
  // with errors, what is shown of them (no error: errors.errors is 0)
  matgmsh::MidSurfaceModel mid;
  std::size_t midSerial = 0;
  matgmsh::ShellErrorsDisplay errors;
  // the box of the automatic size of the mesh of the mid-surface: ticked,
  // the automatic size, the size field greyed out; not ticked (by default),
  // the size of the field
  Fl_Check_Button *automaticSize = nullptr;
  GModel *midModel() const
  {
    return inList(mid.model) && mid.model->getSerial() == midSerial ? mid.model : nullptr;
  }
  // the model of the part (the current one, unless it is the mid-surface)
  GModel *source() const
  {
    if(inList(model)) return model;
    GModel *m = GModel::current();
    return m == midModel() ? nullptr : m;
  }
  State()
  {
    for(int i = 0; i < NumViews; i++) {
      tag[i] = -1;
      data[i] = nullptr;
    }
  }
  PView *view(int stage) const
  {
    if(tag[stage] < 0) return nullptr;
    PView *v = PView::getViewByTag(tag[stage]);
    return (v && v->getData() == data[stage]) ? v : nullptr;
  }
};

midsurfacerWindow::midsurfacerWindow(int deltaFontSize) : _state(new State)
{
  FL_NORMAL_SIZE -= deltaFontSize;

  const int section = WB + 2 + BH; // a line, then a title
  const int bar = Fl::scrollbar_size();
  // TW already includes the scrollbar: keep the whole window within the
  // default dock width, otherwise the dock hides its contents as too wide.
  int width = TW - bar;
  // (7 rows: the options of the table without a widget of their own)
  int height = 2 * WB + 42 * BH + 6 * section;
#if defined(HAVE_PLATE_SOLVER)
  height += section + 3 * BH + WB;
#endif

  // The widgets in a scroll, laid out inside TW, the scrollbar to
  // their right: the window takes the height the dock leaves it (it is too
  // tall for a screen of a laptop, where the dock folds a window of fixed
  // height that does not fit), and scrolls when it is shorter than them.
  win = new paletteWindow(width + bar, height,
                          CTX::instance()->nonModalWindows ? true : false,
                          "Midsurfacer");
  win->box(GMSH_WINDOW_BOX);
  Fl_Scroll *scroll = new Fl_Scroll(0, 0, width + bar, height);
  scroll->type(Fl_Scroll::VERTICAL);
  scroll->box(GMSH_WINDOW_BOX);

  int x = 2 * WB, y = WB;
  const int full = width - 4 * WB;

  auto title = [&](const char *label) {
    Fl_Box *line = new Fl_Box(x, y + WB / 2, full, 2);
    line->box(FL_ENGRAVED_FRAME);
    line->labeltype(FL_NO_LABEL);
    y += WB + 2;
    Fl_Box *b = new Fl_Box(x - WB, y, width - 2 * WB, BH, label);
    b->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    y += BH;
  };
  auto input = [&](const char *label, double value, double min, double max,
                   double step, const char *tip) {
    Fl_Value_Input *o = new Fl_Value_Input(x, y, IW, BH, label);
    o->minimum(min);
    o->maximum(max);
    if(CTX::instance()->inputScrolling) o->step(step);
    o->align(FL_ALIGN_RIGHT);
    o->value(value);
    o->tooltip(tip);
    y += BH;
    return o;
  };
  // the field of an option of the table without a widget of its own: a box,
  // a choice or a number, its label given here, its help that of the table
  auto field = [&](const char *name, const char *label) {
    const matgmsh::RunOption *o = matgmsh::findRunOption(name);
    Fl_Widget *w = nullptr;
    if(o->kind == matgmsh::RunOption::Flag)
      w = new Fl_Check_Button(x, y, full, BH, label);
    else if(o->kind == matgmsh::RunOption::Choice) {
      Fl_Choice *c = new Fl_Choice(x, y, full - BB, BH, label);
      for(const std::string &value : o->choices) c->add(value.c_str());
      c->align(FL_ALIGN_RIGHT);
      w = c;
    }
    else {
      Fl_Value_Input *v = new Fl_Value_Input(x, y, IW, BH, label);
      v->minimum(0.);
      v->maximum(1.e22);
      if(CTX::instance()->inputScrolling) v->step(.01);
      v->align(FL_ALIGN_RIGHT);
      w = v;
    }
    w->copy_tooltip(o->help.c_str());
    y += BH;
    fields.emplace_back(o, w);
    return w;
  };
  // the widget of an option of the table
  auto known = [&](const char *name, Fl_Widget *w) {
    fields.emplace_back(matgmsh::findRunOption(name), w);
  };
  // what the stage gave, and the button that runs it
  auto action = [&](int stage, const char *label, const char *tip) {
    status[stage] = new Fl_Box(x, y, full - BB - WB, BH);
    status[stage]->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
    status[stage]->labelcolor(FL_INACTIVE_COLOR);
    push[stage] = new Fl_Button(width - BB - 2 * WB, y, BB, BH, label);
    push[stage]->callback(run_cb, (void *)(intptr_t)stage);
    push[stage]->tooltip(tip);
    y += BH;
  };

  // no default: the mesh size, the filter and the extension all follow it
  thickness =
    input("Thickness (of the thickest wall)", 0., 0., 1.e22, .01,
          "The thickness of the thickest wall of the solid, with some "
          "margin (4 for walls of 3.5): the filter removes the wings whose "
          "erosion thickness is below the threshold times this value, so a "
          "smaller value leaves the wings of the thicker walls. It also "
          "gives the default mesh size and the default length of the "
          "extension");

  title("1. Skin");
  meshSize = input("Mesh size (0: thickness / 10)", 0., 0., 1.e22, .01,
                   "Size of the triangles of the skin; 0 for a tenth of the "
                   "thickness");
  repairSkin = new Fl_Check_Button(x, y, full, BH, "Repair crossing boundaries (slow)");
  repairSkin->tooltip(
    "When meshing the skin, try projecting crossing boundaries on B-spline "
    "faces, then subdivide curves if needed. Click Mesh to rebuild an existing skin.");
  y += BH;
  field("keep-inner-faces", "Keep the faces between the volumes");
  action(Skin, "Mesh",
         "Mesh the surfaces again with first-order triangles of this size. "
         "The next stages use the surface mesh of the model, whoever made it");

  title("2. Medial axis");
  action(Raw, "Compute",
         "Compute the raw medial axis of the skin: the dual of the Delaunay "
         "tetrahedra inside it, with a certificate of their boundary");

  title("3. Filter");
  threshold =
    input("Threshold (fraction of the thickness)", .21, 0., 10., .01,
          "A sheet is removed where its erosion thickness is below this "
          "fraction of the thickness; the wings of the convex edges are "
          "removed too. The topology of the raw medial axis is kept");
  threshold->when(FL_WHEN_RELEASE | FL_WHEN_ENTER_KEY);
  threshold->callback(update_cb);
  branches = new Fl_Check_Button(x, y, full, BH, "Remove the wings by their angle");
  branches->tooltip(
    "A polygon of the raw medial axis that sees its two contacts with the "
    "skin under less than the angle below is a wing if it burns from the "
    "free boundary like the bisector of a wedge does, or if it belongs to a "
    "branch made of such polygons (nine tenths of its area) that touches "
    "the free boundary: it is removed, whatever the threshold and the "
    "thickness. The strip of a mid-sheet along a junction, seen under a "
    "small angle too, stays. The threshold is then set to 0, so that the "
    "mid-sheets end where the wings were attached; a positive threshold "
    "erodes them further and notches these lines");
  branches->callback(branches_cb);
  // the default of the window: wings go whole, and nothing else is eroded
  branches->value(1);
  threshold->value(0.);
  y += BH;
  angle = input("Angle of a wing, at most (degrees)", 135., 1., 180., 1.,
                "The angle under which a polygon of the medial axis sees "
                "its two contacts with the skin: 90 degrees on the wing of "
                "a right-angled edge, 180 between two facing walls. Once "
                "the medial axis is filtered, a new value filters it again");
  angle->when(FL_WHEN_RELEASE | FL_WHEN_ENTER_KEY);
  angle->callback(update_cb);
  protectWalls = new Fl_Check_Button(x, y, full, BH, "Keep wall patches inside wings");
  protectWalls->tooltip(
    "Keep connected interior patches with opposing contacts when a branch "
    "dominated by narrow angles would otherwise be removed as a whole.");
  protectWalls->callback(update_cb);
  y += BH;
  angles = new Fl_Check_Button(x, y, full, BH, "Show the angle of the wings");
  angles->tooltip(
    "The raw medial axis colored by the angle under which its polygons see "
    "their two contacts, where they burn like a wing or belong to a wing "
    "branch (180 for the others, which are never removed): what is below "
    "the angle above is removed. Available once filtered");
  angles->callback(angles_cb);
  y += BH;
  field("filter", "Filter of the raw MAT")->callback(update_cb);
  field("recover-curve-site", "Recover the sites missing on short curves");
  action(Filter, "Filter",
         "Filter the medial axis; the raw medial axis is not computed again");

  title("4. Extension");
  {
    // (in the order of matgmsh::Construction)
    static Fl_Menu_Item kinds[] = {{"The MAT (the CAD not read)", 0, nullptr, nullptr},
                                   {"The CAD (its walls, or a failure)", 0, nullptr, nullptr},
                                   {"The CAD, else the MAT", 0, nullptr, nullptr},
                                   {nullptr}};
    construction = new Fl_Choice(x, y, full - BB, BH, "Construction");
    construction->menu(kinds);
    construction->align(FL_ALIGN_RIGHT);
    construction->tooltip(
      "What makes the mid-surface (--construction of gmshMat): the extended "
      "medial axis; the walls reconstructed from the CAD (paired faces, wall "
      "sections), certified, or a failure; or the walls of the CAD where they "
      "are certified, else the extended medial axis with the contours of the "
      "CAD, the reason said. Click Extend or Mesh to apply the choice.");
    y += BH;
  }
  {
    static int widths[] = {0, 0, 0};
    widths[0] = full / 4;
    widths[1] = full / 3;
    browser = new Fl_Hold_Browser(x, y, full, 5 * BH);
    browser->column_widths(widths);
    browser->callback(select_cb);
    browser->tooltip(
      "The branches of the medial axis, filtered or extended, largest "
      "first: number, area, and how far 95% of the area is from the plane of "
      "the branch. A branch chosen here is shown alone");
    y += 5 * BH;
  }
  length = input("Reach (0: 2 x thickness)", 0., 0., 1.e22, .01,
                 "How far a branch is extended: the length of its band, and "
                 "in its plane the distance to the branch beyond which the "
                 "pieces are dropped");
  branchReach = input("Reach / local thickness (0: off)", 0., 0., 1.e22, .05,
                      "Limit the reach of each branch to this multiple of "
                      "its median wall thickness, up to the reach above.");
  // (12, as gmshMat and the corpus of benchmarks/MAT)
  layers = input("Layers of the bands", 12., 1., 100., 1.,
                 "Number of rows of triangles across the band that extends a "
                 "branch that is not flat");
  localTrim = new Fl_Check_Button(x, y, full, BH, "Trim only near extended junctions");
  localTrim->tooltip(
    "Keep the parts of a curved sheet that cross the same plane far from "
    "the edges being extended. Check the resulting junctions for overlaps.");
  y += BH;
  field("keep-plates", "Keep the flat part of the plates in their branch");
  field("planes-before-cusps", "Fit the planes before flattening the cusps");
  field("simplify", "Coarser MAT, edges under (fraction of the thickness)");
  action(Extension, "Extend",
         "Extend every branch of the filtered medial axis at once, as gmshMat "
         "does: the flat part of each plate made a branch of its own, the "
         "cusps under the ribs flattened; then every branch gets the surface that "
         "extends it, not cut (the plane of the flat branches, a band along "
         "the free boundary of the others; view \"MAT surfaces before the "
         "cut\"), all these surfaces and the skin are cut together, once, "
         "and each branch keeps the pieces attached to it (view \"MAT pieces "
         "after the cut\", -1 on what is dropped). The branches stop exactly "
         "on each other and share their vertices where they meet");
  push[Extension]->callback(extend_cb, nullptr);
  saveAs = new Fl_Button(x, y, BB, BH, "Save...");
  saveAs->callback(save_cb);
  saveAs->tooltip(
    "Save the medial axis as it is now (filtered, or extended) as an MSH "
    "file: one surface per branch, and its edges in four groups of lines: "
    "on the skin, inside the part, junctions, and along another branch "
    "(where an extended branch stops on a sheet without sharing its "
    "vertices)");
  reset = new Fl_Button(width - BB - 2 * WB, y, BB, BH, "Reset");
  reset->callback(reset_cb, nullptr);
  reset->tooltip("Take the extension back: back to the filtered medial axis");
  y += BH;

  title("5. Mesh of the mid-surface with Grazer (12)");
  surfaceSize = input("Mesh size", 0., 0., 1.e22, .01,
                      "Target size for Grazer on the triangulated mid-surface "
                      "(--mesh-midsurface of gmshMat), needed to mesh it "
                      "unless the box Automatic size below is ticked. An open "
                      "support without a thickness needs a positive size.");
  Fl_Check_Button *automaticSize = new Fl_Check_Button(x, y, full, BH, "Automatic size");
  _state->automaticSize = automaticSize;
  automaticSize->value(0);
  automaticSize->tooltip(
    "The automatic size of gmshMat (--mesh-midsurface auto): half the "
    "thickness, in one mesh; on a solid part its chord deviation is said, "
    "with a warning beyond 0.08 wall thicknesses on more than 1% of the "
    "area; Mesh open mid-surface needs the thickness. Ticked, the mesh size "
    "above is greyed out and not used. Not ticked by default: the mesh size "
    "above is the size of the mesh");
  automaticSize->callback([](Fl_Widget *w, void *data) {
    auto size = static_cast<Fl_Value_Input *>(data);
    if(static_cast<Fl_Check_Button *>(w)->value()) size->deactivate();
    else size->activate();
  }, surfaceSize);
  y += BH;
  rawLines = new Fl_Check_Button(x, y, full, BH, "Keep the junction lines of the raw MAT");
  rawLines->tooltip(
    "Curves of the model, besides its boundaries and its junctions: the "
    "junction lines of the raw medial axis that the filter made inner (a wing "
    "removed there: the ridge of a roof, a thickness step, a corner), at "
    "least as long as the thickness, where the extension keeps their sheet "
    "(not in a branch replaced by its plane)");
  y += BH;
  {
    static Fl_Menu_Item kinds[] = {{"Triangles", 0, nullptr, nullptr},
                                   {"Quadrangles (quad-dominant)", 0, nullptr, nullptr},
                                   {nullptr}};
    elements = new Fl_Choice(x, y, full - BB, BH, "Elements");
    elements->menu(kinds);
    elements->value(0);
    elements->align(FL_ALIGN_RIGHT);
    elements->tooltip(
      "Grazer (Mesh.Algorithm 12) runs on the triangulation of each surface. "
      "With quadrangles, its triangles are placed along "
      "the cross field of the boundary and recombined (Blossom), then "
      "improved by the quad optimizer of Gmsh (QuadOpt); a few triangles may "
      "remain");
    y += BH;
  }
  holeRows = new Fl_Check_Button(x, y, full, BH, "Rows of quadrangles around the circular holes");
  holeRows->value(1);
  holeRows->deactivate();
  elements->callback([](Fl_Widget *w, void *data) {
    auto rows = static_cast<Fl_Check_Button *>(data);
    if(static_cast<Fl_Choice *>(w)->value() == 1) rows->activate();
    else rows->deactivate();
  }, holeRows);
  holeRows->tooltip(
    "With quadrangles: a row of quadrangles around each circular hole (a "
    "rosette), two rows around a hole of more than 6 across, as wide as the "
    "radius of the hole and not wider than the mesh size; one row, or none, "
    "where there is no room for them (a hole near an edge or a wall). They "
    "are put before the quad optimizer, which keeps them. Not ticked: no "
    "row; the holes still get an even number of elements around them. The "
    "ends of tubes are not holes");
  y += BH;
  mergePoints = new Fl_Check_Button(x, y, full, BH, "Merge the points closer than the shortest edge");
  mergePoints->value(0);
  mergePoints->tooltip(
    "The two points of the model at the ends of a curve shorter than the "
    "shortest edge allowed (2, or half the mesh size if that is less) made "
    "one in the mesh, where no element turns over and none more is beyond "
    "the limits of the specification: the curve and one of the points are "
    "taken out of the model, the curves of that point end at the other one. "
    "Not ticked by default: it changes the model. After it, mesh again with "
    "this button (a new model), not with the menus of Gmsh");
  y += BH;
  bendLines = new Fl_Check_Button(x, y, full, BH, "Curves along the bends");
  bendLines->value(0);
  bendLines->tooltip(
    "A curve of the model along each bend of the mid-surface, in its middle "
    "(where it turns by 20 degrees or more, more sharply than a radius of "
    "three times the thickness): the mesh folds along it, its rows follow "
    "it, no element is warped across it. Not where it would be shorter than "
    "two shortest edges or would run along a curve; its ends go to a point "
    "of the model closer than the shortest edge. Not ticked by default: it "
    "changes the model");
  y += BH;
  centerWalls = new Fl_Check_Button(x, y, full, BH, "Center mesh between CAD walls (slow)");
  centerWalls->value(0);
  centerWalls->tooltip(
    "Try to move interior shell nodes closer to the middle of opposing "
    "faces of a single CAD solid. Boundaries and junctions stay fixed. "
    "Checking the intersections can take several minutes on large meshes.");
  y += BH;
  field("simplify-model", "Coarser model, edges under (fraction of the thickness)");
  action(Mesh, "Mesh",
         "Put the extended MAT (Extend first if it is not) in "
         "a discrete model of its own, \"MAT mid-surface\", made current: one "
         "surface per branch (and per piece of it), its curves its boundaries and "
         "its junctions, no threshold of angle; and mesh it with the Frontal-Delaunay "
         "algorithm on the triangulation (Mesh.Algorithm 12) and the size map "
         "of Gmsh. The menus of Gmsh then act on it (mesh it again, save it). "
         "A mesh with errors (a folded quadrangle that no diagonal splits, a "
         "node whose link is not connected...) is kept as any other, with a "
         "view of the elements in cause; its errors are said in the messages, "
         "and again when it is exported to PERMAS or solved");
  push[Mesh]->callback(mesh_cb);
  meshOpen = new Fl_Button(x, y, full, BH, "Mesh open mid-surface");
  meshOpen->tooltip(
    "Run Grazer (Mesh.Algorithm 12) directly on the current triangulated "
    "mid-surface, e.g. an open MSH file. Set Mesh size above and choose "
    "triangles or quadrangles. This skips steps 1 to 4. The input stays in "
    "its original model. Use File > Save As to save the resulting mesh.");
  meshOpen->callback([](Fl_Widget *, void *data) {
    static_cast<midsurfacerWindow *>(data)->meshOpenMidSurface();
  }, this);
  y += BH;

#if defined(HAVE_PLATE_SOLVER)
  title("6. Free vibration of the meshed shell");
  computeModesButton = new Fl_Button(x, y, full, BH, "Compute vibration modes");
  computeModesButton->tooltip("First 10 elastic modes. Uses the Plate/Shell solver units, thickness, materials and supports. An unassigned surface uses its selected material (initially steel); without supports the shell vibrates freely.");
  computeModesButton->callback([](Fl_Widget *, void *p) {
    static_cast<midsurfacerWindow *>(p)->computeModes();
  }, this);
  computeModesButton->deactivate(); y += BH + WB;
  modeChoice = new Fl_Choice(x, y, full, BH);
  modeChoice->tooltip("Select a single mode and its natural frequency in Hz.");
  modeChoice->callback([](Fl_Widget *w, void *panel) {
    auto solver = FlGui::instance()->plateSolver;
    if(!solver->selectMode(static_cast<Fl_Choice *>(w)->value()) && FlGui::available()) {
      auto status = static_cast<midsurfacerWindow *>(panel)->modeStatus;
      status->copy_label(solver->message().c_str());
      status->copy_tooltip(solver->message().c_str());
      status->labelcolor(FL_RED);
    }
  }, this);
  modeChoice->deactivate(); y += BH;
  modeStatus = new Fl_Box(x, y, full, BH);
  modeStatus->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_CLIP);
  modeStatus->labelcolor(FL_INACTIVE_COLOR);
  y += BH;
#endif

  title("Show");
  {
    static const char *labels[NumStages] = {"Skin", "Raw", "Filtered",
                                            "Extended", "Mesh"};
    // twenty-fourths of the row, for labels of unequal lengths
    static const int share[NumStages + 1] = {0, 4, 8, 13, 19, 24};
    Fl_Group *row = new Fl_Group(x, y, full, BH);
    for(int i = 0; i < NumStages; i++) {
      int x0 = x + share[i] * full / 24, x1 = x + share[i + 1] * full / 24;
      visible[i] = new Fl_Check_Button(x0, y, x1 - x0, BH, labels[i]);
      visible[i]->callback(display_cb, (void *)(intptr_t)i);
      if(i) visible[i]->deactivate();
    }
    row->end();
    y += BH;
  }
  byThickness = new Fl_Check_Button(x, y, full, BH, "Color by the local thickness");
  byThickness->value(1);
  byThickness->callback(thickness_cb);
  byThickness->tooltip(
    "The extended MAT and the mesh of the mid-surface colored by the local "
    "thickness of the MAT: at each point twice the radius of the ball of the "
    "MAT at the nearest node of the filtered MAT in the same branch (on what "
    "extends a branch, its thickness where it ends). Not ticked: by branch");
  y += BH;

  known("thickness", thickness);
  known("mesh-size", meshSize);
  known("repair-skin", repairSkin);
  known("collapse-threshold", threshold);
  known("wing-branches", branches);
  known("wing-angle", angle);
  known("protect-walls", protectWalls);
  known("construction", construction);
  known("extension-length", length);
  known("branch-reach", branchReach);
  known("extension-layers", layers);
  known("local-trim", localTrim);
  known("mesh-midsurface", surfaceSize);
  known("midsurface-raw-lines", rawLines);
  known("midsurface-quads", elements);
  known("hole-rows", holeRows);
  known("merge-points", mergePoints);
  known("bend-lines", bendLines);
  known("center-walls", centerWalls);
  // every field at the default of the table, and every option of the table
  // offered by the window has its field
  {
    const matgmsh::RunOptions defaults;
    for(auto &f : fields)
      setFieldValue(f.second, matgmsh::runOptionNumber(defaults, *f.first));
    for(const matgmsh::RunOption &o : matgmsh::runOptions()) {
      if(!(o.frontEnds & matgmsh::RunWindow)) continue;
      if(std::none_of(fields.begin(), fields.end(),
                      [&](const std::pair<const matgmsh::RunOption *, Fl_Widget *> &f) {
                        return f.first == &o;
                      }))
        Msg::Error("Midsurfacer: no field for the option %s", o.name.c_str());
    }
  }

  scroll->end();
  win->resizable(scroll);
  win->end();
  // as narrow as the option window, wider as one likes; of any height
  ((paletteWindow *)win)->followWidth(width / 2, width - 2 * WB);
  ((paletteWindow *)win)->sizeRange(width + bar, std::min(height, 12 * BH));
  FL_NORMAL_SIZE += deltaFontSize;
}

bool midsurfacerWindow::options(matgmsh::RunOptions &o, std::string &error,
                                int stage) const
{
  // (a field the window greys out, as the box of the wings does the one of
  // the wall patches, gives the default of the table; the size greyed out by
  // the box of the automatic size, -1: the automatic size)
  const matgmsh::RunOptions defaults;
  std::map<std::string, double> numbers;
  for(const auto &f : fields)
    numbers[f.first->camel] = f.second->active() ? fieldValue(f.second) :
                                                  matgmsh::runOptionNumber(defaults, *f.first);
  if(_state->automaticSize->value())
    numbers[matgmsh::findRunOption("mesh-midsurface")->camel] = -1.;
  o = defaults;
  if(!matgmsh::runOptionsOfNumbers(numbers, {}, o, error)) return false;
  if(stage < 0) return true;
  o.stage = stage >= Mesh ? matgmsh::LastStage::Mesh :
            stage == Extension ? matgmsh::LastStage::Extended :
                                 matgmsh::LastStage::Filtered;
  return matgmsh::validRunOptions(o, error);
}

midsurfacerWindow::~midsurfacerWindow()
{
  delete _state;
  Fl::delete_widget(win);
}

void midsurfacerWindow::show()
{
  GModel *mid = _state->midModel();
  if(_state->mid.model && !mid && !modelBusy()) _dropMid();
#if defined(HAVE_PLATE_SOLVER)
  if(!mid || !mid->getNumMeshElements(2)) {
    computeModesButton->deactivate();
    modeChoice->clear(); modeChoice->deactivate();
    modeStatus->copy_label("");
  }
#endif
  // the skin as it is now, whoever meshed it
  std::size_t faces, meshed, triangles;
  GModel *model = GModel::current();
  if(model == mid && _state->source()) model = _state->source();
  countSkin(model, faces, meshed, triangles);
  if(!faces)
    status[Skin]->copy_label("No surface in the model");
  else if(!triangles)
    status[Skin]->copy_label("Not meshed");
  else
    status[Skin]->copy_label(
      text("%zu triangles on %zu of %zu surfaces", triangles, meshed, faces)
        .c_str());
  const bool shown = opt_mesh_surface_edges(0, GMSH_GET, 0) ||
                     opt_mesh_surface_faces(0, GMSH_GET, 0);
  visible[Skin]->value(model != mid && model->getVisibility() && shown);
  visible[Mesh]->value(mid && mid->getVisibility() && shown);
  win->show();
}

void midsurfacerWindow::_say(int stage, const std::string &what,
                             const std::string &more)
{
  status[stage]->copy_label(what.c_str());
  status[stage]->copy_tooltip(more.empty() ? what.c_str() : more.c_str());
  status[stage]->redraw();
  Msg::Info("Midsurfacer, %s: %s", stageName[stage], what.c_str());
  if(!more.empty())
    Msg::Info("Midsurfacer, %s: %s", stageName[stage], more.c_str());
}

// the stages from this one on are to be computed again: their views go
void midsurfacerWindow::_forget(int fromStage)
{
  _dropMid();
  for(int i = std::max(fromStage, (int)Raw); i < NumStages; i++) {
    if(PView *v = _state->view(i)) delete v;
    _state->tag[i] = -1;
    _state->data[i] = nullptr;
    status[i]->copy_label("");
    status[i]->copy_tooltip("");
    visible[i]->value(0);
    visible[i]->deactivate();
  }
  // the branches listed are those of the filtered MAT
  if(fromStage <= Filter) _listBranches(true);
  // the angles of the branches are those of the raw MAT
  if(fromStage <= Raw) {
    if(PView *v = _state->view(Angles)) delete v;
    _state->tag[Angles] = -1;
    _state->data[Angles] = nullptr;
    angles->value(0);
  }
}

// the view of a stage, colored by sheet
void midsurfacerWindow::_view(int stage)
{
  const matgmsh::Result &r = _state->session.result();
  const matgmsh::Mesh &mesh = stage == Raw ? r.raw :
                                     stage == Filter ? r.filtered :
                                                       _state->work;
  if(mesh.triangles.empty()) return;
  if(PView *old = _state->view(stage)) delete old;
  matgmsh::Mesh coarse;
  const matgmsh::Mesh &shown = displayed(mesh, .25 * thickness->value(), coarse);
  PView *view =
    meshView(shown, std::string("MAT ") + stageName[stage], [&](std::size_t t) {
      return t < shown.branch.size() ? (double)shown.branch[t] : 0.;
    });
  _state->tag[stage] = view->getTag();
  _state->data[stage] = view->getData();
  visible[stage]->activate();
}

// The branches of the MAT shown in the list: forgotten (reset: the filtered
// MAT is to be given again), or listed again.
void midsurfacerWindow::_listBranches(bool reset)
{
  State &s = *_state;
  if(reset) {
    _dropMid();
    for(int i : {(int)Selected, (int)Extension, (int)Thickness, (int)Surfaces, (int)Pieces}) {
      if(PView *v = s.view(i)) delete v;
      s.tag[i] = -1;
      s.data[i] = nullptr;
    }
    visible[Extension]->value(0);
    visible[Extension]->deactivate();
    s.work = matgmsh::Mesh{};
    s.workData = matgmsh::MidSurfaceData{};
    s.prepared = matgmsh::Mesh{};
    s.hasWork = s.extended = false;
    s.selected = -1;
    s.planes.clear();
  }
  browser->clear();
  if(!s.hasWork) return;
  s.planes = matgmsh::branchPlanes(s.work);
  const double flat = .1 * thickness->value();
  int line = 0, chosen = 0;
  for(const matgmsh::BranchPlane &p : s.planes) {
    line++;
    browser->add(text("%d\t%.6g\t%s (%.2g)", p.branch, p.area,
                      p.deviation <= flat ? "flat" : "curved", p.deviation)
                   .c_str());
    if(p.branch == s.selected) chosen = line;
  }
  if(chosen)
    browser->value(chosen);
  else
    s.selected = -1;
}

void midsurfacerWindow::selectBranch()
{
  State &s = *_state;
  if(PView *v = s.view(Selected)) delete v;
  s.tag[Selected] = -1;
  s.data[Selected] = nullptr;
  const int line = browser->value();
  if(line < 1 || line > (int)s.planes.size()) {
    s.selected = -1;
    FlGui::instance()->updateViews(true);
    drawContext::global()->draw();
    return;
  }
  const matgmsh::BranchPlane &p = s.planes[line - 1];
  s.selected = p.branch;
  const bool flat = p.deviation <= .1 * thickness->value();
  matgmsh::Mesh coarse;
  const matgmsh::Mesh &shown =
    displayed(s.work, .25 * thickness->value(), coarse,
              [&](std::size_t t) { return t < s.work.branch.size() && s.work.branch[t] == p.branch; });
  PView *view = meshView(shown, "MAT branch", [](std::size_t) { return 1.; });
  view->getOptions()->showScale = 0;
  s.tag[Selected] = view->getTag();
  s.data[Selected] = view->getData();
  // the branch alone
  for(int i = Raw; i < NumStages; i++) {
    visible[i]->value(0);
    display(i, false);
  }
  angles->value(0);
  if(PView *v = s.view(Angles))
    opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 0);
  FlGui::instance()->updateViews(true);
  opt_view_visible(view->getIndex(), GMSH_SET | GMSH_GUI, 1);
  status[Extension]->copy_label(
    text("Branch %d: area %.6g, %s (95%% within %.2g of its plane)", p.branch,
         p.area, flat ? "flat" : "curved", p.deviation)
      .c_str());
  drawContext::global()->draw();
}

void midsurfacerWindow::extend()
{
  _extend(true);
}

bool midsurfacerWindow::_extend(bool force)
{
  if(!run(Extension)) return false;
  State &s = *_state;
  matgmsh::RunOptions o;
  std::string error;
  if(!options(o, error, Extension)) {
    Msg::Error("Midsurfacer: %s", error.c_str());
    _say(Extension, "Invalid options", error);
    return false;
  }
  const auto &recipe = o.recipe, &last = s.extensionOptions.recipe;
  if(!force && s.extended && recipe.reach == last.reach &&
     o.construction == s.extensionOptions.construction &&
     recipe.branchReach == last.branchReach &&
     recipe.layers == last.layers && recipe.planesBeforeCusps == last.planesBeforeCusps &&
     recipe.splitPlates == last.splitPlates && recipe.simplify == last.simplify &&
     recipe.ownedExtension == last.ownedExtension &&
     recipe.localTrim == last.localTrim) return true;
  modelLock lock(modelLock::ifFree);
  if(!lock) return false;
  EveryCore everyCore;
  _dropMid();
  status[Extension]->copy_label("Extending all the branches at once...");
  win->redraw();
  Fl::flush();
  std::string what;
  try {
    if(_extendAll(what)) {
      if(PView *v = s.view(Selected)) delete v;
      s.tag[Selected] = -1;
      s.data[Selected] = nullptr;
      _view(Extension);
      _thicknessView();
      _listBranches(false);
      s.extensionOptions = o;
      _showOnly(Extension);
      _say(Extension, what);
      FlGui::instance()->updateViews(true);
      drawContext::global()->draw();
      return true;
    }
  }
  catch(const std::exception &e) { what = e.what(); }
  catch(const std::string &e) { what = e; }
  catch(const char *e) { what = e ? e : ""; }
  catch(...) { what = "Unknown error during medial axis extension"; }
  if(what.empty()) what = "The medial axis extension failed";
  Msg::Warning("Midsurfacer: %s", what.c_str());
  _restoreFilter();
  _say(Extension, "Extension failed; filtered MAT restored", what);
  return false;
}

// every branch of the filtered MAT at once, with the recipe of gmshMat: the
// MAT prepared (its plates, its cusps), the surfaces that extend its
// branches, one cut, the pieces that each one keeps
bool midsurfacerWindow::_extendAll(std::string &what)
{
  using namespace matgmsh;
  State &s = *_state;
  const Result &r = s.session.result();
  RunOptions o;
  std::string error;
  if(!options(o, error, Extension)) {
    what = error;
    return false;
  }
  const MidSurfaceOptions &recipe = o.recipe;
  matgmsh::Mesh prepared = r.filtered;
  const PreparedMat how = prepareMidSurface(prepared, recipe);
  GlobalExtension g;
  std::string fallback;
  if(!extendStage(prepared, r, o, s.source(), how, g, fallback, error)) {
    what = error;
    return false;
  }
  for(const ExtensionSurface &e : g.report) {
    std::string members;
    for(std::size_t i = 1; i < e.branches.size(); i++)
      members += text("%s%d", i > 1 ? ", " : " with ", e.branches[i]);
    if(e.planar)
      Msg::Info("Midsurfacer, branch %d%s: in its plane, %zu pieces of %zu "
                "kept, area %.6g for %.6g (%.6g of it in cusps along the "
                "junctions), %zu triangles, %zu faces prolonged at %zu "
                "reentrant corners%s",
                e.branch, members.c_str(), e.keptFragments, e.fragments,
                e.addedArea, e.area, e.cusps, e.addedTriangles, e.fences,
                e.corners,
                e.reachesEnd ? "; a kept piece reaches the end of the plane" : "");
    else
      Msg::Info("Midsurfacer, branch %d: band, %zu pieces of %zu kept, area "
                "%.6g added to %.6g, %zu triangles%s",
                e.branch, e.keptFragments, e.fragments, e.addedArea, e.area,
                e.addedTriangles,
                e.reachesEnd ? "; a kept piece reaches the end of the band" : "");
  }
  what = text("MAT: %zu branches extended at once, %zu surfaces cut together "
              "(%.2g s), kept pieces found in %d rounds%s",
              g.extended.size(), g.report.size(), g.seconds, g.rounds,
              g.settled ? "" : " (they alternate between two sets: the smaller one is taken)");
  if(g.construction != "mat")
    what = text("CAD: %zu branches reconstructed (%.2g s)", g.extended.size(), g.seconds);
  else if(!fallback.empty())
    what += "; the CAD asked for first: " + fallback;
  if(g.specks)
    what += text("; %zu branches of less than %.3g left as they are", g.specks,
                 recipe.minArea());
  if(g.unextended)
    what += text("; %zu branches neither flat nor with a free boundary left as they are",
                 g.unextended);
  if(g.leftOut)
    what += text("; %zu surfaces that are not walls left out", g.leftOut);
  // the views of what happened: the surfaces before the cut, the pieces after
  const struct {
    int slot;
    const matgmsh::Mesh *mesh;
    const char *name;
  } views[] = {{Surfaces, &g.surfaces, "MAT surfaces before the cut"},
               {Pieces, &g.pieces, "MAT pieces after the cut"}};
  for(const auto &v : views) {
    if(PView *old = s.view(v.slot)) delete old;
    if(v.mesh->triangles.empty()) continue;
    matgmsh::Mesh coarse;
    const matgmsh::Mesh &shown = displayed(*v.mesh, recipe.gridSize(), coarse);
    PView *view = meshView(shown, v.name, [&](std::size_t i) {
      return i < shown.branch.size() ? (double)shown.branch[i] : 0.;
    });
    s.tag[v.slot] = view->getTag();
    s.data[v.slot] = view->getData();
  }
  s.work = std::move(g.result);
  s.workData = std::move(g.data);
  s.prepared = std::move(prepared);
  s.extended = true;
  return true;
}

// the result of a stage alone in the scene: the other stages hidden, and the
// skin with them, which hides what is inside it
void midsurfacerWindow::_showOnly(int stage)
{
#if defined(HAVE_PLATE_SOLVER)
  if(stage != Mesh && FlGui::instance()->plateSolver)
    FlGui::instance()->plateSolver->hideMode();
#endif
  for(int i = 0; i < NumStages; i++) {
    bool on = (i == stage);
    if(i == Mesh && !_state->midModel()) on = false;
    if(i != Skin && i != Mesh && !_state->view(i)) on = false;
    if(i == Skin && stage == Skin) on = true;
    visible[i]->value(on);
    display(i, false);
  }
  angles->value(0);
  if(PView *v = _state->view(Angles))
    opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 0);
}

void midsurfacerWindow::update()
{
  if(_state->session.hasFiltered()) run(Filter);
}

void midsurfacerWindow::showAngles()
{
  const matgmsh::Result &r = _state->session.result();
  if(!angles->value()) {
    if(PView *v = _state->view(Angles))
      opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 0);
    if(_state->view(Filter)) {
      visible[Filter]->value(1);
      display(Filter, false);
    }
    drawContext::global()->draw();
    return;
  }
  if(!_state->session.hasFiltered() || r.contactAngle.empty()) {
    Msg::Warning("Midsurfacer: filter the medial axis first to see the angle "
                 "of its wings");
    angles->value(0);
    return;
  }
  bool created = false;
  if(!_state->view(Angles)) {
    matgmsh::Mesh coarse;
    const matgmsh::Mesh &mesh = displayed(r.raw, .25 * thickness->value(), coarse);
    PViewDataList *data = new PViewDataList();
    for(std::size_t t = 0; t < mesh.triangles.size() / 3; t++) {
      std::vector<double> *values = data->incrementList(1, TYPE_TRI);
      for(int component = 0; component < 3; component++)
        for(int corner = 0; corner < 3; corner++)
          values->push_back(
            mesh.xyz[3 * mesh.triangles[3 * t + corner] + component]);
      // 180 for what is never removed: it does not burn like a wing, or it
      // has no area
      double a = 180.;
      const int p = t < mesh.parent.size() ? mesh.parent[t] : -1;
      if(p >= 0 && (std::size_t)p < r.contactAngle.size() &&
         r.wingCandidate[p] && r.contactAngle[p] == r.contactAngle[p])
        a = r.contactAngle[p];
      values->insert(values->end(), {a, a, a});
    }
    data->setName("MAT wing angle");
    data->setFileName("mat_wing_angle.pos");
    data->finalize();
    PView *view = new PView(data);
    PViewOptions *o = view->getOptions();
    o->intervalsType = PViewOptions::Discrete;
    o->nbIso = 12; // bands of 15 degrees
    o->rangeType = PViewOptions::Custom;
    o->customMin = 0.;
    o->customMax = 180.;
    _state->tag[Angles] = view->getTag();
    _state->data[Angles] = data;
    created = true;
  }
  for(int i = Raw; i < NumStages; i++) {
    visible[i]->value(0);
    display(i, false);
  }
  if(created) FlGui::instance()->updateViews(true);
  if(PView *v = _state->view(Angles))
    opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 1);
  drawContext::global()->draw();
}

void midsurfacerWindow::display(int stage, bool draw)
{
#if defined(HAVE_PLATE_SOLVER)
  if(draw && FlGui::instance()->plateSolver)
    FlGui::instance()->plateSolver->hideMode();
#endif
  int on = visible[stage]->value() ? 1 : 0;
  if(stage == Skin || stage == Mesh)
    _showModels();
  else if(stage == Extension) {
    // the extended MAT colored by branch, or by the local thickness
    PView *t = _state->view(Thickness);
    const bool thick = t && byThickness->value();
    if(PView *v = _state->view(Extension))
      opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, on && !thick);
    if(t) opt_view_visible(t->getIndex(), GMSH_SET | GMSH_GUI, on && thick);
  }
  else if(PView *v = _state->view(stage))
    opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, on);
  if(draw) drawContext::global()->draw();
}

// The mesh options are those of all the models: the model of the part is
// hidden when the mesh of the mid-surface is shown without the skin, and the
// mid-surface model is current while it is shown, so that the menus of Gmsh
// act on it.
void midsurfacerWindow::_showModels()
{
  State &s = *_state;
  GModel *mid = s.midModel(), *source = s.source();
  const bool skin = visible[Skin]->value(), mesh = mid && visible[Mesh]->value();
  if(mid) mid->setVisibility(mesh);
  if(source) source->setVisibility(skin || !mesh);
  opt_mesh_surface_edges(0, GMSH_SET | GMSH_GUI, skin || mesh);
  if(!skin && !mesh) opt_mesh_surface_faces(0, GMSH_SET | GMSH_GUI, 0);
  // (on a mesh with errors, what is in cause instead of the thickness)
  PView *errors = s.view(MeshErrors);
  if(PView *v = s.view(MeshThickness))
    opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, mesh && byThickness->value() && !errors);
  if(errors) opt_view_visible(errors->getIndex(), GMSH_SET | GMSH_GUI, mesh);
  GModel *current = mesh ? mid : source;
  if(current && current != GModel::current()) {
    GModel::setCurrent(current);
    FlGui::instance()->rebuildTree();
  }
}

void midsurfacerWindow::_dropMid()
{
  State &s = *_state;
  for(int view : {MeshThickness, MeshErrors}) {
    if(PView *v = s.view(view)) delete v;
    s.tag[view] = -1;
    s.data[view] = nullptr;
  }
  s.errors = matgmsh::ShellErrorsDisplay();
  if(GModel *mid = s.midModel()) {
#if defined(HAVE_PLATE_SOLVER)
    FlGui::instance()->plateSolver->forgetModel(mid);
#endif
    // (deleting it changes the stamps of the models, not the part)
    const bool clean = !s.stamps.changed();
    GModel *source = s.source(), *current = GModel::current();
    if(source && (current == mid || current == source)) {
      GModel::setCurrent(source);
      source->setVisibility(1);
    }
    delete mid;
    // Removing a model can shift the index of another selected input.
    if(current != mid && inList(current)) GModel::setCurrent(current);
    if(clean) s.stamps.record();
    FlGui::instance()->rebuildTree();
  }
  s.mid = matgmsh::MidSurfaceModel{};
  s.midSerial = 0;
  visible[Skin]->label("Skin");
  byThickness->activate();
  status[Mesh]->copy_label("");
  status[Mesh]->copy_tooltip("");
  visible[Mesh]->value(0);
  visible[Mesh]->deactivate();
#if defined(HAVE_PLATE_SOLVER)
  computeModesButton->deactivate();
  modeChoice->clear(); modeChoice->deactivate();
  modeStatus->copy_label("");
  modeStatus->copy_tooltip("");
#endif
}

#if defined(HAVE_PLATE_SOLVER)
bool midsurfacerWindow::computeModes()
{
  GModel *mid = _state->midModel();
  if(modelBusy() || !mid || !mid->getNumMeshElements(2)) return false;
  _showOnly(Mesh);
  auto solver = FlGui::instance()->plateSolver;
  modeStatus->copy_label("Computing vibration modes...");
  win->redraw(); Fl::flush();
  bool ok = solver->computeModes();
  if(FlGui::available() && !ok) {
    modeStatus->copy_label(solver->message().c_str());
    modeStatus->copy_tooltip(solver->message().c_str());
    modeStatus->labelcolor(FL_RED);
  }
  return ok;
}

void midsurfacerWindow::syncModes(GModel *model, const Fl_Choice &choices)
{
  modeChoice->clear(); modeChoice->deactivate();
  modeStatus->copy_label("");
  modeStatus->copy_tooltip("");
  if(!model || model != _state->midModel()) return;
  for(int i = 0; i + 1 < choices.size(); ++i)
    modeChoice->add(choices.text(i));
  if(choices.value() >= 0) modeChoice->value(choices.value());
  else modeChoice->value(static_cast<const Fl_Menu_Item *>(nullptr));
  modeChoice->activate();
  if(choices.value() < 0) return;
  _showOnly(Mesh);
  if(PView *v = _state->view(MeshThickness))
    opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 0);
  modeStatus->labelcolor(FL_FOREGROUND_COLOR);
  modeStatus->copy_label("Peak amplitude: 10% of mesh diagonal");
  modeStatus->copy_tooltip(FlGui::instance()->plateSolver->message().c_str());
}
#endif

void midsurfacerWindow::_thicknessView()
{
  State &s = *_state;
  if(PView *v = s.view(Thickness)) delete v;
  s.tag[Thickness] = -1;
  s.data[Thickness] = nullptr;
  if(!s.extended || s.work.triangles.empty()) return;
  PView *view = nullptr;
  if(!s.workData.wallThickness.empty()) {
    // At a step there is no single nodal thickness at the interface.
    view = meshView(s.work, "MAT local thickness", [&](std::size_t i) {
      return s.workData.wallThickness.at(s.work.branch[i]);
    });
  }
  else {
    const std::vector<double> t = matgmsh::localThickness(s.work, s.workData, s.prepared);
    std::vector<std::size_t> triangles(s.work.triangles.begin(), s.work.triangles.end());
    view = nodeView(s.work.xyz, triangles, t, "MAT local thickness");
  }
  s.tag[Thickness] = view->getTag();
  s.data[Thickness] = view->getData();
}

// meshes the skin again, at the size asked for (the model is locked by the
// caller): the faces between the volumes of an assembly left out first (see
// matgmsh::prepareSkin)
bool midsurfacerWindow::_skin()
{
  GModel *model = GModel::current();
  matgmsh::RunOptions o;
  std::string error, said;
  if(!options(o, error, Skin)) {
    Msg::Error("Midsurfacer: %s", error.c_str());
    _say(Skin, "Invalid options", error);
    return false;
  }
  const double size = o.recipe.skinMeshSize();
  status[Skin]->copy_label("Meshing...");
  win->redraw();
  FlGui::check();
  bool ok = false;
  try {
    ok = matgmsh::prepareSkin(model, o, true, said, error);
  }
  catch(const std::exception &e) {
    error = e.what();
  }
  catch(...) {
    error = "Unknown error while meshing the skin";
  }
  CTX::instance()->meshChanged();
  if(!FlGui::available()) return false; // closed while meshing
  if(!said.empty()) Msg::Info("Midsurfacer: %s", said.c_str());
  std::size_t faces, meshed, triangles;
  countSkin(model, faces, meshed, triangles);
  if(!ok || !meshed) {
    if(!error.empty()) Msg::Error("Midsurfacer: %s", error.c_str());
    _say(Skin, faces ? text("Failed: %zu of %zu surfaces meshed", meshed, faces) : error, error);
    return false;
  }
  // the surfaces that the mesher left without triangles (generally small
  // ones, whose 1D mesh failed) do not stop the MAT: the nodes of their
  // boundaries are sites all the same
  if(meshed < faces) {
    Msg::Warning("Midsurfacer: %zu of %zu surfaces left without triangles, the "
                 "nodes of their boundaries taken by the MAT",
                 faces - meshed, faces);
    _say(Skin, text("%zu triangles of size %g, %zu surfaces without",
                    triangles, size, faces - meshed));
    return true;
  }
  _say(Skin, text("%zu triangles of size %g", triangles, size));
  return true;
}

bool midsurfacerWindow::run(int target)
{
  using namespace matgmsh;
  modelLock lock(modelLock::ifFree);
  if(!lock) return false;
  State &s = *_state;
  // the part, current again if the mid-surface was
  if(GModel::current() == s.midModel() && s.source()) {
    GModel::setCurrent(s.source());
    FlGui::instance()->rebuildTree();
  }
  GModel *model = GModel::current();
  EveryCore everyCore;

  if(!(thickness->value() > 0.)) {
    Msg::Error("Midsurfacer: give the thickness of the thickest wall first");
    return false;
  }
  RunOptions o;
  {
    std::string invalid;
    if(!this->options(o, invalid, target)) {
      Msg::Error("Midsurfacer: %s", invalid.c_str());
      return false;
    }
  }
  // (the raw MAT kept as a mesh, which the window shows, and what it needs
  // to be filtered again; the balls of what the filter removes always kept:
  // the box of the planes kept within their walls can be ticked after the
  // filter)
  Options options = matOptions(o);
  options.removedBalls = true;

  bool viewsChanged = false;
  auto busy = [&](int stage) {
    status[stage]->copy_label("Running...");
    win->redraw();
    FlGui::check();
  };
  auto failed = [&](int stage, const std::string &error) {
    Msg::Error("Midsurfacer: %s", error.c_str());
    if(!FlGui::available()) return;
    status[stage]->copy_label("Failed (see the messages)");
    status[stage]->copy_tooltip(error.c_str());
    FlGui::instance()->updateViews(true);
    drawContext::global()->draw();
  };
  // A stage is shown as soon as it is computed, the later ones included: a
  // click on Extend in a model without mesh shows the skin, the raw MAT
  // and the filtered MAT one after the other before the extension.
  auto done = [&](int stage) {
    if(!FlGui::available()) return;
    _showOnly(stage);
    if(viewsChanged) FlGui::instance()->updateViews(true);
    viewsChanged = false;
    drawContext::global()->draw(false);
  };
  // the warnings of the stages, each said once for a raw MAT
  auto warn = [&]() {
    for(const std::string &w : s.session.result().warnings)
      if(s.said.insert(w).second) Msg::Warning("Midsurfacer: %s", w.c_str());
  };
  std::string error;

  // 1. the skin: meshed if asked for, or if no surface has triangles (those
  // that the mesher left without, whose 1D mesh failed, would fail again: the
  // MAT takes the nodes of their boundaries)
  std::size_t faces, meshed, triangles;
  countSkin(model, faces, meshed, triangles);
  // Reuse a meshed exterior skin. An assembly in contact still needs the
  // original exterior-skin preparation, even if its unfragmented interfaces
  // are represented by distinct CAD faces. Once prepared, it is reused too.
  bool prepareAssembly = false;
  if(target != Skin && faces && meshed) {
    std::string preparation, preparationError;
    try {
      preparation = assemblySkinPreparation(model);
    }
    catch(const std::exception &e) {
      preparationError = e.what();
    }
    catch(...) {
      preparationError = "Could not check the exterior skin of the assembly";
    }
    if(!preparation.empty() && !model->getOCCInternals())
      preparationError = "The existing skin contains an " + preparation +
        ". Prepare its exterior skin before computing the medial axis.";
    if(!preparationError.empty()) {
      _forget(Raw);
      // The views and work mesh are gone; discard the cached raw/filter
      // results too, so that Show angles cannot revive an earlier model.
      (void)s.session.take();
      s.model = model;
      // Dropping an earlier mid-surface can make its source current.
      if(GModel::current() != model) {
        GModel::setCurrent(model);
        FlGui::instance()->rebuildTree();
      }
      failed(Skin, preparationError);
      return false;
    }
    if(!preparation.empty()) {
      prepareAssembly = true;
      Msg::Info("Midsurfacer: preparing and meshing the exterior skin because %s",
                preparation.c_str());
    }
  }
  if(target == Skin || !meshed || prepareAssembly) {
    _forget(Raw);
    viewsChanged = true;
    if(!_skin()) {
      if(FlGui::available()) {
        FlGui::instance()->updateViews(true);
        drawContext::global()->draw();
      }
      return false;
    }
    done(Skin);
  }
  if(target == Skin) return true;

  // 2. the raw MAT: kept, unless it is asked for, or the model or its mesh
  // changed
  if(target == Raw || !s.session.hasRaw() || s.model != model ||
     s.stamps.changed() || s.recover != (int)options.recoverCurveSite) {
    _forget(Raw);
    viewsChanged = true;
    busy(Raw);
    bool ok = s.session.raw(model, options, error);
    if(!FlGui::available()) return false;
    if(!ok) {
      failed(Raw, error);
      return false;
    }
    s.model = model;
    s.stamps.record();
    s.recover = options.recoverCurveSite;
    s.threshold = -1.;
    s.said.clear();
    const Result &r = s.session.result();
    _say(Raw,
         text("Certificate %s (%.3g s)",
              r.tet.certified ? "passed" : "FAILED", r.rawSeconds),
         text("%zu sites, %zu tetrahedra of which %zu are interior, %zu "
              "polygons. The certificate (the interior tetrahedra are "
              "bounded by a closed surface through every site, with the "
              "Euler characteristic of the skin) %s",
              r.tet.sites, r.tet.tetrahedra, r.tet.interior, r.tet.polygons,
              r.tet.certified ? "passed" : "FAILED"));
    _view(Raw);
    warn();
    done(Raw);
  }
  if(target == Raw) return true;

  // 3. the filter: kept, unless it is asked for or its parameters changed
  if(target == Filter || !s.session.hasFiltered() ||
     s.thickness != options.thickness ||
     s.threshold != options.collapseThreshold ||
     s.branches != (int)options.wingBranches || s.filter != (int)options.filter ||
     s.angle != options.branchAngle || s.protectWalls != options.protectWalls) {
    _forget(Filter);
    viewsChanged = true;
    busy(Filter);
    bool ok = s.session.filter(model, options, error);
    if(!FlGui::available()) return false;
    if(!ok) {
      failed(Filter, error);
      return false;
    }
    s.thickness = options.thickness;
    s.threshold = options.collapseThreshold;
    s.branches = options.wingBranches;
    s.filter = (int)options.filter;
    s.angle = options.branchAngle;
    s.protectWalls = options.protectWalls;
    const Result &r = s.session.result();
    const Topology &t = r.filteredTopology;
    std::string what =
      text("%zu piece%s, Euler characteristic %lld", t.components,
           t.components == 1 ? "" : "s", t.euler);
    if(r.collapse.computed && r.collapse.wireEdges)
      what += text(", %zu edges without surface", r.collapse.wireEdges);
    what += text(" (%.3g s)", r.filterSeconds);
    std::string more =
      text("%zu triangles in %zu piece%s, Euler characteristic %lld, %zu "
           "free edges, %zu junction edges",
           t.triangles, t.components, t.components == 1 ? "" : "s", t.euler,
           t.freeEdges, t.junctionEdges);
    if(options.wingBranches && r.collapse.computed)
      more += text("; %zu of the %zu branches of the raw medial axis are "
                   "wings",
                   r.collapse.wingBranches, r.collapse.branches);
    _say(Filter, what, more);
    _view(Filter);
    warn();
    s.work = r.filtered;
    s.workData = r.filteredData;
    s.hasWork = true;
    _listBranches(false);
    done(Filter);
  }
  // 4. and 5., the extension and the mesh, have their own buttons (see
  // extend and meshMidSurface)
  return true;
}

// Takes the extension back: the filtered MAT again.
void midsurfacerWindow::resetExtension()
{
  modelLock lock(modelLock::ifFree);
  if(!lock) return;
  State &s = *_state;
  if(!s.extended) {
    Msg::Info("Midsurfacer: no extension to take back");
    return;
  }
  _restoreFilter();
  _say(Extension, "Back to the filtered medial axis");
}

void midsurfacerWindow::_restoreFilter()
{
  _listBranches(true);
  State &s = *_state;
  s.work = s.session.result().filtered;
  s.workData = s.session.result().filteredData;
  s.hasWork = true;
  _listBranches(false);
  _showOnly(Filter);
  FlGui::instance()->updateViews(true);
  drawContext::global()->draw();
}

// The MAT as it is now, filtered or extended, with its branches and its
// classified edges.
void midsurfacerWindow::save(const std::string &name)
{
  State &s = *_state;
  if(!s.hasWork) {
    Msg::Warning("Midsurfacer: filter the medial axis first");
    return;
  }
  std::string file = name;
  if(file.empty()) {
    if(!fileChooser(FILE_CHOOSER_CREATE, "Save the mid-surface", "*.msh")) return;
    file = fileChooserGetName(1);
  }
  if(file.empty()) return;
  if(file.size() < 4 || file.compare(file.size() - 4, 4, ".msh")) file += ".msh";
  matgmsh::ClassifiedEdges c;
  std::string error;
  const std::vector<double> thickness =
    matgmsh::localThickness(s.work, s.workData,
                            s.extended ? s.prepared : s.session.result().filtered);
  // (an ASCII file, as it has always been)
  if(!matgmsh::writeClassifiedMesh(s.work, s.session.result().skin, file, c, error,
                                          &thickness, "MAT local thickness", nullptr, false,
                                          &s.workData.wallThickness)) {
    Msg::Error("Midsurfacer: %s", error.c_str());
    return;
  }
  const std::string what =
    text("Saved %zu branches; edges: %zu on the skin, %zu inside, %zu at junctions, "
         "%zu along another branch",
         c.branches, c.onSkin, c.inside, c.junction, c.along);
  status[Extension]->copy_label(what.c_str());
  status[Extension]->copy_tooltip((what + " (" + file + ")").c_str());
  Msg::Info("Midsurfacer: %s, in '%s'", what.c_str(), file.c_str());
}

void midsurfacerWindow::meshMidSurface()
{
  using namespace matgmsh;
  State &s = *_state;
  // the earlier stages first: the filter if it is missing or out of date,
  // then the extension if it is not made
  if(!_extend(false)) return;
  modelLock lock(modelLock::ifFree);
  if(!lock) return;
  EveryCore everyCore;
  _dropMid();
  RunOptions o;
  std::string error;
  if(!options(o, error, Mesh)) {
    Msg::Error("Midsurfacer: %s", error.c_str());
    _say(Mesh, "Invalid options", error);
    return;
  }
  const MidSurfaceOptions &recipe = o.recipe;
  status[Mesh]->copy_label("Building the discrete model...");
  win->redraw();
  FlGui::check();
  const bool built = buildMidSurfaceModel(s.work, s.workData, recipe, s.mid, error);
  if(inList(s.mid.model)) s.midSerial = s.mid.model->getSerial();
  if(!built) {
    Msg::Error("Midsurfacer: %s", error.c_str());
    status[Mesh]->copy_label("Failed (see the messages)");
    status[Mesh]->copy_tooltip(error.c_str());
    s.stamps.record();
    return;
  }
  status[Mesh]->copy_label("Meshing...");
  win->redraw();
  FlGui::check();
  std::vector<std::size_t> elements;
  std::vector<double> values;
  ShellErrors found;
  const bool meshed = meshStage(s.mid, s.prepared, o, s.source(), elements, values, error, &found);
  if(!FlGui::available()) return;
  // (a mesh with errors is the mesh: only a mesh that failed goes)
  if(!meshed) {
    // A hidden GModel can still be selected and exported from the File menu.
    _dropMid();
    s.stamps.record();
    _say(Mesh, "Meshing failed: " + error, error);
    FlGui::instance()->updateViews(true);
    drawContext::global()->draw();
    Msg::Error("Midsurfacer: %s", error.c_str());
    return;
  }
  // the local thickness of each element (that of its wall): element data on
  // the model of the mid-surface, the thickness of its export as a PERMAS .dat
  std::map<int, std::vector<double> > thicknessAt;
  for(std::size_t i = 0; i < elements.size() && i < values.size(); i++)
    if(std::isfinite(values[i])) thicknessAt[(int)elements[i]] = {values[i]};
  if(!thicknessAt.empty()) {
    PView *view = new PView("MAT mid-surface thickness", "ElementData", s.mid.model,
                            thicknessAt, 0., 1);
    view->getOptions()->visible = 0;
    s.tag[MeshThickness] = view->getTag();
    s.data[MeshThickness] = view->getData();
  }
  // A mesh with errors, each said (see meshStage): their number before the
  // count of its elements, one line each in the detail, the marks of what is
  // in cause in a view shown with it instead of the thickness.
  s.errors = shellErrorsDisplay(found);
  if(!s.errors.marks.empty()) {
    PView *view = new PView(s.errors.viewName, "ElementData", s.mid.model, s.errors.marks, 0., 1);
    s.tag[MeshErrors] = view->getTag();
    s.data[MeshErrors] = view->getData();
  }
  const MidSurfaceModel &m = s.mid;
  std::string more =
    text("The discrete model \"MAT mid-surface\": %zu surfaces of %zu branches, %zu "
         "curves (%zu at junctions, %zu on the boundary), built in %.3g s; %zu nodes "
         "merged into a neighbor closer than %.3g, %zu slits "
         "closed, %zu holes and %zu surfaces of less than %.3g filled and left out; "
         "meshed in %.3g s: %zu triangles, %zu quadrangles, %zu nodes, %zu surfaces "
         "without elements",
         m.surfaces, m.branches, m.curves, m.junctions, m.boundaries, m.buildSeconds,
         m.merged, m.mergeLength, m.slits, m.holes, m.specks, recipe.minArea(), m.meshSeconds,
         m.triangles, m.quadrangles, m.nodes,
         m.failed);
  if(m.branches > 1 && !m.junctions)
    more += ". The branches share no curve: where one stops on another, their "
            "meshes are not connected (the edges \"along another branch\" of "
            "Save...)";
  if(s.errors.errors) more += ". " + s.errors.count + ":\n" + s.errors.detail;
  _showMesh(more);
}

void midsurfacerWindow::meshOpenMidSurface()
{
  using namespace matgmsh;
  modelLock lock(modelLock::ifFree);
  if(!lock) return;
  State &s = *_state;
  // (an open mid-surface has no thickness: the options are not validated as
  // those of a solid)
  RunOptions o;
  std::string invalid;
  if(!options(o, invalid, -1)) {
    _say(Mesh, "Invalid options", invalid);
    return;
  }
  MidSurfaceOptions recipe = o.recipe;
  recipe.reconstructWalls = false;
  recipe.simplifyModel = 0.;
  // The box Automatic size: half the thickness, as for a solid; otherwise
  // the size of the field, never one chosen in silence.
  if(s.automaticSize->value()) {
    if(!(recipe.thickness > 0.) || !std::isfinite(recipe.thickness)) {
      _say(Mesh, "Enter a thickness",
           "The automatic size is half the thickness: set Thickness at the "
           "top, or untick the box Automatic size and set Mesh size in step 5.");
      thickness->take_focus();
      return;
    }
    recipe.meshSize = recipe.meshMaxSize();
  }
  if(!(recipe.meshSize > 0.) || !std::isfinite(recipe.meshSize)) {
    _say(Mesh, "Enter a positive mesh size",
         "Set Mesh size in step 5, or tick the box Automatic size with a "
         "thickness. An open mid-surface needs no thickness otherwise.");
    surfaceSize->take_focus();
    return;
  }

  // Repeating the action while the result is current reuses its input.
  GModel *current = GModel::current();
  GModel *source = current == s.midModel() ? s.source() : current;
  std::size_t faces = 0, meshed = 0, triangles = 0;
  if(source) countSkin(source, faces, meshed, triangles);
  if(!triangles) {
    _say(Mesh, "No input triangles",
         "Open a triangulated mid-surface first, or use Mesh for a solid.");
    return;
  }

  // Keep the previous mesh and its views until Grazer succeeds.
  EveryCore everyCore;
  status[Mesh]->copy_label("Running Grazer (12)...");
  win->redraw();
  Fl::flush();
  MidSurfaceModel result;
  std::string error;
  bool ok = false;
  try {
    ok = remeshTriangulatedMidSurface(source, recipe, result, error);
  }
  catch(const std::exception &e) { error = e.what(); }
  catch(const std::string &e) { error = e; }
  catch(const char *e) { error = e ? e : ""; }
  catch(...) { error = "Unknown error during mid-surface meshing"; }
  const bool separate = inList(result.model) && result.model != source &&
                        result.model != s.midModel();
  if(!FlGui::available() || !ok || !separate ||
     !(result.triangles || result.quadrangles)) {
    if(inList(current)) GModel::setCurrent(current);
    if(separate) delete result.model;
    if(!FlGui::available()) return;
    if(error.empty()) error = "Grazer did not produce a mid-surface mesh";
    _say(Mesh, "Grazer failed (see messages)", error);
    Msg::Error("Midsurfacer: %s", error.c_str());
    return;
  }

  _forget(Raw);
  (void)s.session.take();
  s.model = source;
  s.mid = std::move(result);
  s.midSerial = s.mid.model->getSerial();
  visible[Skin]->label("Input");
  status[Skin]->copy_label(text("%zu input triangles", triangles).c_str());
  status[Skin]->copy_tooltip("The original triangulated mid-surface");
  // A MAT parent or thickness view can cover the mesh even when its
  // source model is hidden. Keep the data accessible in the views list.
  for(PView *v : PView::list)
    if(v->getData()->hasModel(source))
      opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 0);
  byThickness->deactivate();
  _showMesh(text("Open mid-surface with %zu input triangles on %zu surfaces. "
                 "Grazer meshed %zu surfaces in %.3g s. The input model is "
                 "unchanged. Use File > Save As to save the current mesh.",
                 triangles, meshed, s.mid.surfaces,
                 s.mid.buildSeconds + s.mid.meshSeconds));
}

void midsurfacerWindow::_showMesh(const std::string &details)
{
  State &s = *_state;
  s.stamps.record();
  const auto &m = s.mid;
  std::string what = m.quadrangles ?
    text("%zu quads, %zu triangles", m.quadrangles, m.triangles) :
    text("%zu triangles", m.triangles);
  if(m.failed) what = text("%zu empty surfaces, ", m.failed) + what;
  if(s.errors.errors) what = s.errors.count + ", " + what;
  _say(Mesh, what, text("Grazer (12), %s, target size %g. ", what.c_str(),
                        m.specification.target) + details);
  if(m.triangles) opt_mesh_triangles(0, GMSH_SET | GMSH_GUI, 1);
  if(m.quadrangles) opt_mesh_quadrangles(0, GMSH_SET | GMSH_GUI, 1);
  visible[Mesh]->activate();
#if defined(HAVE_PLATE_SOLVER)
  if(m.triangles || m.quadrangles) computeModesButton->activate();
#endif
  FlGui::instance()->updateViews(true);
  _showOnly(Mesh);
  drawContext::global()->draw();
}

#endif
