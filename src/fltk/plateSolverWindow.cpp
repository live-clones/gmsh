// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
// See the LICENSE.txt file in the Gmsh root directory for license information.

#include "plateSolverWindow.h"

#if defined(HAVE_PLATE_SOLVER)

#include <algorithm>
#include <cmath>
#include <exception>
#include <memory>
#include <limits>
#include <set>
#include <sstream>
#include <FL/Fl_Group.H>
#include <FL/Fl_Scroll.H>
#include "FlGui.h"
#include "midsurfacerWindow.h"
#include "paletteWindow.h"
#include "openglWindow.h"
#include "sceneTool.h"
#include "selectionDriver.h"
#include "drawContext.h"
#include "Context.h"
#include "GModel.h"
#include "GFace.h"
#include "GEdge.h"
#include "GVertex.h"
#include "GmshMessage.h"
#include "OpenFile.h"
#include "Options.h"
#include "PView.h"
#include "PViewDataGModel.h"
#include "PViewDataList.h"
#include "PViewOptions.h"
#include "fileDialogs.h"
#include "mechanics/MatMechanics.h"
#include "mesh/MatShellRefusal.h"

namespace mech = matgmsh::mechanics;

namespace {
// These callbacks deliberately leave selection and visualization options out
// of the solver state: changing the camera or a highlight does not stale a solve.
void changed(Fl_Widget *, void *data)
{ static_cast<plateSolverWindow *>(data)->invalidate(); }

std::string tagText(const std::vector<int> &tags)
{
  std::ostringstream s;
  for(int tag : tags) { if(s.tellp() > 0) s << ' '; s << tag; }
  return s.str();
}

bool samePhysical(const mech::Physical &a, const mech::Physical &b)
{
  return a.dim == b.dim && a.tag == b.tag && a.name == b.name &&
         a.entities == b.entities;
}

// Compare values as well as counts: another tool can move nodes, replace a
// physical or edit the thickness view without changing the number of elements.
bool sameMesh(const mech::Mesh &a, const mech::Mesh &b)
{
  if(a.model != b.model || a.nodeTags != b.nodeTags || a.xyz != b.xyz ||
     a.elements.size() != b.elements.size() ||
     a.physicals.size() != b.physicals.size() ||
     a.groups.size() != b.groups.size()) return false;
  for(std::size_t i = 0; i < a.elements.size(); ++i) {
    const auto &x = a.elements[i], &y = b.elements[i];
    if(x.tag != y.tag || x.surface != y.surface || x.nodes != y.nodes ||
       x.thickness != y.thickness || x.material != y.material) return false;
  }
  for(std::size_t i = 0; i < a.physicals.size(); ++i)
    if(!samePhysical(a.physicals[i], b.physicals[i])) return false;
  for(std::size_t i = 0; i < a.groups.size(); ++i)
    if(!samePhysical(a.groups[i].physical, b.groups[i].physical) ||
       a.groups[i].nodes != b.groups[i].nodes ||
       a.groups[i].cells != b.groups[i].cells) return false;
  return true;
}

mech::Options options(const plateSolverWindow &w)
{
  mech::Options o;
  o.backend = w.backend->value() ? mech::Options::PetscMumps : mech::Options::Eigen;
  o.lengthToMeters = w.units->value() ? 1. : .001;
  o.defaultThickness = w.thickness->value();
  o.thicknessView = w.thicknessView->value();
  o.drillingFactor = w.drilling->value();
  return o;
}

bool sameOptions(const mech::Options &a, const mech::Options &b)
{
  return a.backend == b.backend && a.lengthToMeters == b.lengthToMeters &&
    a.defaultThickness == b.defaultThickness &&
    a.thicknessView == b.thicknessView && a.drillingFactor == b.drillingFactor &&
    a.fallbackMaterial == b.fallbackMaterial;
}
} // namespace

struct plateSolverWindow::State {
  std::vector<mech::Material> materials = mech::materials();
  std::vector<mech::Physical> physicals;
  mech::Solution solution;
  mech::ModalSolution modal;
  mech::Options modalOptions;
  modelStamps modalStamps;
  std::size_t modalSerial = 0;
  int modeTag = -1;
  PViewData *modeData = nullptr;
  PView *modeView() const
  {
    PView *v = modeTag < 0 ? nullptr : PView::getViewByTag(modeTag);
    if(!v || v->getData() != modeData) return nullptr;
    for(auto model : GModel::list)
      if(model == modal.mesh.model && model->getSerial() != modalSerial) return nullptr;
    auto *data = dynamic_cast<PViewDataGModel *>(v->getData());
    return data && data->hasModel(modal.mesh.model) ? v : nullptr;
  }
  std::vector<int> views;
  std::array<int, 3> stressTags{{-1, -1, -1}};
  int deformedStressTag = -1, deformedStressField = -1;
  double deformedStressFactor = std::numeric_limits<double>::quiet_NaN();
  std::size_t serial = 0;
  std::size_t listedModel = 0;
  bool valid = false;
  Fl_Scroll *form = nullptr;
  std::string message;
};

plateSolverWindow::plateSolverWindow(int deltaFontSize) : _state(new State)
{
  FL_NORMAL_SIZE -= deltaFontSize;
  const int bar = Fl::scrollbar_size(), width = TW - bar;
  const int left = WB, field = width * 2 / 5, right = width - WB;
  const int height = 20 * BH + 4 * WB;
  int y = WB;
  win = new paletteWindow(TW, height, CTX::instance()->nonModalWindows,
                          "Plate/Shell solver");
  win->box(GMSH_WINDOW_BOX);
  _state->form = new Fl_Scroll(0, 0, TW, height);
  _state->form->type(Fl_Scroll::VERTICAL);
  auto heading = [&](const char *label) {
    Fl_Box *b = new Fl_Box(left, y, right - left, BH, label);
    b->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    b->labelfont(FL_BOLD); y += BH;
  };
  auto choice = [&](const char *label, const char *items) {
    Fl_Choice *c = new Fl_Choice(field, y, right - field, BH, label);
    c->add(items); c->value(0); y += BH + WB; return c;
  };
  auto input = [&](const char *label) {
    Fl_Input *i = new Fl_Input(field, y, right - field, BH, label);
    y += BH + WB; return i;
  };
  auto number = [&](const char *label, double value) {
    Fl_Value_Input *i = new Fl_Value_Input(field, y, right - field, BH, label);
    i->value(value); y += BH + WB; return i;
  };
  auto button = [&](const char *label, Fl_Callback *callback) {
    Fl_Button *b = new Fl_Button(left, y, right - left, BH, label);
    b->callback(callback, this); y += BH + WB; return b;
  };
  auto pair = [&](const char *a, Fl_Callback *acb,
                  const char *b, Fl_Callback *bcb) {
    auto row = new Fl_Group(left, y, right - left, BH);
    const int half = (right - left - WB) / 2;
    auto x = new Fl_Button(left, y, half, BH, a); x->callback(acb, this);
    auto z = new Fl_Button(left + half + WB, y, right - left - half - WB, BH, b);
    z->callback(bcb, this); row->end(); y += BH + WB;
  };

  heading("Surface mesh");
  pair("Load mesh...", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->load();
  }, "Use current / refresh", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->refresh();
  });
  meshInfo = new Fl_Box(left, y, right - left, 2 * BH, "No mesh selected");
  meshInfo->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_WRAP);
  y += 2 * BH + WB;
  color = choice("Color mesh", "Elementary entity|Physical group|Element type");
  color->callback([](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->colorMesh();
  }, this);

  heading("Physical groups: supports and loads");
  dimension = choice("Select", "Points|Curves|Surfaces"); dimension->value(1);
  tags = input("Entity tags");
  tags->tooltip("Space- or comma-separated entity tags. Pick in the scene or select a physical group below.");
  button("Pick entities in scene", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->pick();
  });
  condition = choice("Condition", "clamped|simply supported|free|fixx|fixy|fixz|fixrx|fixry|fixrz|forcex|forcey|forcez");
  condition->tooltip("Simply supported: normal translation fixed for each incident surface, rotations free. Add fixx/fixy/... where needed to remove in-plane rigid motions.");
  loadValue = number("Total force [N]", 1000.);
  loadValue->tooltip("Signed total force distributed over the physical group, not a force per node.");
  button("Assign condition / load", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->assignCondition();
  });

  heading("Materials (isotropic, SI properties)");
  auto allSurfaces = button("Select all surfaces", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->selectAllSurfaces();
  });
  allSurfaces->tooltip("Select every surface of the current model, including hidden surfaces. Then choose a material and click Assign to surfaces.");
  material = choice("Database", "");
  material->clear();
  for(const auto &m : _state->materials) material->add(m.name.c_str());
  material->value(0);
  material->callback([](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->chooseMaterial();
  }, this);
  materialName = input("Material name");
  young = number("Young's E [Pa]", 210.e9);
  poisson = number("Poisson ratio", .3);
  density = number("Density [kg/m3]", 7850.);
  for(Fl_Widget *w : std::vector<Fl_Widget *>{materialName, young, poisson, density})
    w->callback(changed, this);
  pair("Store material", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->storeMaterial();
  }, "Assign to surfaces", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->assignMaterial();
  });
  groups = new Fl_Hold_Browser(left, y, right - left, 5 * BH);
  groups->format_char(0);
  groups->callback([](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->selectGroup();
  }, this);
  groups->tooltip("Click to select a group's entities. Materials use Physical Surface material:name.");
  y += 5 * BH + WB;
  button("Remove selected physical group", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->removeGroup();
  });

  heading("MITC solve");
  units = choice("Mesh length unit", "mm (forces in N)|m (forces in N)");
  thicknessView = input("Thickness view");
  thicknessView->tooltip("Empty: automatically find MAT thickness. Thickness is constant per element in the mesh length unit.");
  thickness = number("Fallback thickness", 0.);
  thickness->tooltip("0: require thickness data. A positive value is used only where thickness data are missing, in mesh units.");
  backend = choice("Linear solver", "Eigen sparse direct|PETSc / MUMPS");
#if !defined(HAVE_PETSC)
  backend->mode(1, FL_MENU_INACTIVE);
#endif
  drilling = number("Drilling factor", 1.e-3);
  drilling->tooltip("Dimensionless drilling rotation stabilization; default 0.001.");
  for(Fl_Widget *w : std::vector<Fl_Widget *>{units, thicknessView, thickness,
                      backend, drilling}) w->callback(changed, this);
  computeButton = button("Compute", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->compute();
  });
  status = new Fl_Box(left, y, right - left, 4 * BH);
  status->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_WRAP);
  y += 4 * BH + WB;
  resultField = choice("Result", "Displacement|von Mises envelope [MPa]|von Mises top [MPa]|von Mises bottom [MPa]");
  resultField->value(1);
  resultField->tooltip("Von Mises: sampled maximum in each element, without nodal averaging. Envelope includes through-thickness shear; top and bottom are the free faces relative to the element normal.");
  deformed = new Fl_Check_Button(left, y, right - left, BH, "Show deformed mesh");
  deformed->value(1); y += BH + WB;
  deformationScale = number("Deformation scale", 1.);
  for(Fl_Widget *w : std::vector<Fl_Widget *>{resultField, deformed, deformationScale})
    w->callback([](Fl_Widget *, void *p) {
      static_cast<plateSolverWindow *>(p)->display();
    }, this);
  saveButton = button("Save displacements and stresses...", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->save();
  });
  saveButton->deactivate();
  heading("Free vibration");
  computeModesButton = button("Compute vibration modes", [](Fl_Widget *, void *p) {
    static_cast<plateSolverWindow *>(p)->computeModes();
  });
  computeModesButton->tooltip("First 10 modes using the shell thickness, supports and materials. Unassigned surfaces use the selected database material. Static loads do not enter the eigenproblem.");
  modeChoice = choice("Mode / frequency", "");
  modeChoice->clear(); modeChoice->deactivate();
  modeChoice->tooltip("Display the selected mode. Its peak translation is drawn at 10% of the mesh diagonal; the colors show relative amplitude.");
  modeChoice->callback([](Fl_Widget *w, void *p) {
    static_cast<plateSolverWindow *>(p)->selectMode(static_cast<Fl_Choice *>(w)->value());
  }, this);
  // Include the bottom margin in the vertical scrolling range.
  new Fl_Box(left, y, 1, WB);
  _state->form->end(); win->resizable(_state->form); win->end();
  auto palette = static_cast<paletteWindow *>(win);
  palette->followWidth(width / 2, right);
  palette->sizeRange(TW, 12 * BH);
  palette->whenRevealed([](void *p) {
    static_cast<plateSolverWindow *>(p)->refresh();
  }, this);
  chooseMaterial();
  _say("Load or use a surface mesh, assign materials and supports, then compute.");
  FL_NORMAL_SIZE += deltaFontSize;
}

plateSolverWindow::~plateSolverWindow()
{
  Fl::remove_check(_checkModeMesh, this);
  if(sceneTool::owner() == win) sceneTool::stop();
  // Results remain ordinary post-processing views when the tool is closed.
  delete win;
  delete _state;
}

void plateSolverWindow::_say(const std::string &message, bool error)
{
  _state->message = message;
  status->copy_label(message.c_str()); status->copy_tooltip(message.c_str());
  status->labelcolor(error ? FL_RED : FL_FOREGROUND_COLOR);
  status->redraw();
  if(error) Msg::Warning("Plate/Shell solver: %s", message.c_str());
}

std::string plateSolverWindow::message() const { return _state->message; }

void plateSolverWindow::_syncModes()
{
  if(FlGui::available() && FlGui::instance()->midsurfacer)
    FlGui::instance()->midsurfacer->syncModes(_state->modal.mesh.model, *modeChoice);
}

void plateSolverWindow::_dropModes()
{
  if(_state->modal.modes.empty()) return;
  Fl::remove_check(_checkModeMesh, this);
  if(PView *v = _state->modeView()) delete v;
  _state->modeTag = -1;
  _state->modeData = nullptr;
  _state->modal = mech::ModalSolution{};
  modeChoice->clear(); modeChoice->deactivate();
  _syncModes();
  if(FlGui::available()) FlGui::instance()->updateViews(true);
}

void plateSolverWindow::forgetModel(GModel *model)
{
  if(model && ((_state->valid && _state->solution.mesh.model == model) ||
               _state->modal.mesh.model == model))
    invalidate();
}

void plateSolverWindow::hideMode()
{
  if(PView *v = _state->modeView())
    opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 0);
  if(modeChoice->value() >= 0) {
    modeChoice->value(static_cast<const Fl_Menu_Item *>(nullptr));
    _syncModes();
  }
}

bool plateSolverWindow::_currentModes()
{
  if(_state->modal.modes.empty()) return false;
  auto settings = options(*this);
  settings.fallbackMaterial = materialName->value();
  mech::Mesh mesh;
  std::string error;
  if(GModel::current() == _state->modal.mesh.model &&
     GModel::current()->getSerial() == _state->modalSerial &&
     sameOptions(settings, _state->modalOptions) &&
     mech::readMesh(GModel::current(), settings, mesh, error) &&
     sameMesh(mesh, _state->modal.mesh))
    return true;
  _dropModes();
  _say("The mesh, supports, material or thickness changed. Compute vibration modes again.");
  colorMesh();
  return false;
}

void plateSolverWindow::_checkModeMesh(void *tool)
{
  if(modelBusy() || !FlGui::available()) return;
  auto panel = static_cast<plateSolverWindow *>(tool);
  State &s = *panel->_state;
  if(s.modal.modes.empty()) return;
  if(s.modalStamps.changed() || GModel::current() != s.modal.mesh.model ||
     GModel::current()->getSerial() != s.modalSerial) {
    s.modalStamps.record();
    panel->_currentModes();
  }
}

bool plateSolverWindow::computeModes()
{
  modelLock lock(modelLock::ifFree);
  if(!lock || !storeMaterial()) return false;
  if(sceneTool::owner() == win) sceneTool::stop();
  if(_state->valid) _currentResult();
  _dropModes();
  auto settings = options(*this);
  settings.fallbackMaterial = materialName->value();
  _say("Computing the first 10 elastic vibration modes...");
  _state->form->deactivate(); win->redraw(); Fl::flush();
  mech::ModalSolution result;
  std::string error;
  bool ok = false;
  try {
    // (a mid-surface mesh with errors is solved with them: said again)
    matgmsh::sayShellErrors(GModel::current(), "Plate/Shell solver");
    ok = mech::solveModes(GModel::current(), settings, _state->materials, 10, result, error);
  }
  catch(const std::exception &e) { error = e.what(); }
  catch(const std::string &e) { error = e; }
  catch(...) { error = "Unexpected vibration solver error; see the message console."; }
  if(!FlGui::available()) return false;
  _state->form->activate();
  if(!ok || result.modes.empty()) {
    _say(error.empty() ? "No elastic vibration mode was found." : error, true);
    colorMesh();
    return false;
  }
  _state->modal = std::move(result);
  _state->modalOptions = settings;
  _state->modalSerial = GModel::current()->getSerial();
  _state->modalStamps.record();
  Fl::add_check(_checkModeMesh, this);
  for(std::size_t i = 0; i < _state->modal.modes.size(); ++i) {
    std::ostringstream label;
    label.precision(6);
    label << "Mode " << i + 1 << ": " << _state->modal.modes[i].frequencyHz << " Hz";
    modeChoice->add(label.str().c_str());
  }
  modeChoice->activate();
  return _displayMode(0);
}

bool plateSolverWindow::selectMode(int index)
{
  modelLock lock(modelLock::ifFree);
  return lock && _currentModes() && _displayMode(index);
}

bool plateSolverWindow::_displayMode(int index)
{
  if(index < 0 || (std::size_t)index >= _state->modal.modes.size()) return false;
  const auto &mesh = _state->modal.mesh;
  auto values = _state->modal.modes[index].displacement;
  if(mesh.xyz.empty() || values.size() != 3 * mesh.xyz.size()) {
    _say("The eigenvector does not match the mesh nodes.", true);
    return false;
  }
  auto lo = mesh.xyz.front(), hi = lo;
  double peak = 0.;
  for(std::size_t i = 0; i < mesh.xyz.size(); ++i) {
    for(int k = 0; k < 3; ++k) {
      lo[k] = std::min(lo[k], mesh.xyz[i][k]);
      hi[k] = std::max(hi[k], mesh.xyz[i][k]);
    }
    peak = std::max(peak, std::hypot(std::hypot(values[3*i], values[3*i+1]), values[3*i+2]));
  }
  if(!std::isfinite(peak) || peak <= 0.) {
    _say("This mode has no translational shape to display.", true);
    return false;
  }
  for(double &value : values) value /= peak;
  std::unique_ptr<PViewDataGModel> data(new PViewDataGModel(PViewDataGModel::NodeData));
  const std::string name = modeChoice->text(index);
  data->setName(name + " (relative amplitude)");
  if(!data->addData(mesh.model, mesh.nodeTags, values, 0, 0., 0, 3)) {
    _say("Could not display the eigenvector on the shell mesh.", true);
    return false;
  }
  if(PView *old = _state->modeView()) delete old;
  PView *view = new PView(data.release());
  _state->modeTag = view->getTag();
  _state->modeData = view->getData();
  auto opts = view->getOptions();
  opts->vectorType = PViewOptions::Displacement;
  opts->displacementFactor = .10 * std::hypot(std::hypot(hi[0]-lo[0], hi[1]-lo[1]), hi[2]-lo[2]);
  opts->intervalsType = PViewOptions::Continuous;
  opts->rangeType = PViewOptions::Custom;
  opts->customMin = 0.; opts->customMax = 1.;
  opts->showElement = 1;
  opts->visible = 1;
  for(int tag : _state->views)
    if(PView *v = PView::getViewByTag(tag))
      opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, 0);
  modeChoice->value(index);
  std::ostringstream detail;
  detail << name << ". " << _state->modal.modes.size() << " elastic modes; "
         << _state->modal.rigidModes << " rigid modes excluded. Mass "
         << _state->modal.totalMassKg << " kg. Unassigned material: "
         << _state->modalOptions.fallbackMaterial
         << ". Peak translation displayed at 10% of the mesh diagonal.";
  _say(detail.str());
  _syncModes();
  FlGui::instance()->updateViews(true);
  colorMesh();
  return true;
}

void plateSolverWindow::_dropViews()
{
  // ClearProject resets view tags. If the solved model has gone, a tag can
  // already belong to a newly loaded field; never delete it by its old tag.
  bool modelAlive = false;
  for(GModel *model : GModel::list)
    if(model == _state->solution.mesh.model && model->getSerial() == _state->serial)
      modelAlive = true;
  if(modelAlive)
    for(int tag : _state->views)
      if(PView *v = PView::getViewByTag(tag)) delete v;
  _state->views.clear();
  _state->stressTags.fill(-1);
  _state->deformedStressTag = -1;
  _state->deformedStressField = -1;
  _state->deformedStressFactor = std::numeric_limits<double>::quiet_NaN();
  if(FlGui::available()) FlGui::instance()->updateViews(true);
}

void plateSolverWindow::invalidate()
{
  if(!_state->valid && _state->modal.modes.empty()) return;
  _dropModes();
  _state->valid = false; saveButton->deactivate();
  _dropViews();
  _say("Inputs changed. Compute again to update the results.");
  colorMesh();
}

void plateSolverWindow::show()
{
  refresh(); win->show();
}

void plateSolverWindow::refresh()
{
  if(modelBusy()) return;
  if(_state->valid) _currentResult();
  if(!_state->modal.modes.empty()) _currentModes();
  GModel *model = GModel::current();
  if(model->getNumMeshElements(2) && !model->getNumMeshElements(3))
    computeModesButton->activate();
  else computeModesButton->deactivate();
  if(_state->listedModel != model->getSerial()) tags->value("");
  _state->listedModel = model->getSerial();
  std::ostringstream s;
  s << model->getName() << ": " << model->getNumMeshVertices()
    << " nodes, " << model->getNumMeshElements(2)
    << " surface elements";
  meshInfo->copy_label(s.str().c_str());
  meshInfo->copy_tooltip(s.str().c_str());
  std::string error;
  groups->clear();
  if(!mech::physicalGroups(model, _state->physicals, error)) {
    _say(error, true); return;
  }
  for(const auto &p : _state->physicals) {
    const char *dims[] = {"Point", "Curve", "Surface", "Volume"};
    std::ostringstream row;
    row << dims[std::max(0, std::min(3, p.dim))] << " " << p.tag << ": "
        << p.name << " [" << tagText(p.entities) << "]";
    groups->add(row.str().c_str());
  }
  colorMesh();
}

void plateSolverWindow::load(const std::string &name)
{
  if(modelBusy()) return;
  std::string file = name;
  if(file.empty()) {
    if(!fileChooser(FILE_CHOOSER_SINGLE, "Load surface mesh", "*.msh")) return;
    file = fileChooserGetName(1);
  }
  if(file.empty()) return;
  if(sceneTool::owner() == win) sceneTool::stop();
  invalidate();
  OpenProject(file, true);
  if(!FlGui::available()) return;
  tags->value(""); refresh();
  _say("Mesh loaded. Check units and element thickness, then assign physical groups.");
}

std::vector<int> plateSolverWindow::_tags()
{
  std::string text = tags->value();
  std::replace(text.begin(), text.end(), ',', ' ');
  std::istringstream input(text);
  std::set<int> unique;
  int tag;
  while(input >> tag) {
    if(tag <= 0) { _say("Entity tags must be positive integers.", true); return {}; }
    unique.insert(tag);
  }
  if(!input.eof()) { _say("Use space- or comma-separated integer entity tags.", true); return {}; }
  if(unique.empty()) _say("Select entities in the scene or enter their tags first.", true);
  return {unique.begin(), unique.end()};
}

void plateSolverWindow::pick()
{
  if(modelBusy()) return;
  const int dim = dimension->value();
  const int type = selectionDriver::entityKinds[dim].type;
  selectionDriver::show(type);
  auto selected = std::make_shared<std::vector<int>>();
  auto stamps = std::make_shared<modelStamps>();
  const std::size_t serial = GModel::current()->getSerial();
  sceneTool::start(new functionTool(
    "Plate/Shell entities", type, false,
    [](sceneView *) {
      return "Select entities for supports, loads or materials\n[Click to add, right-click to remove; 'e' to finish, Escape to cancel]";
    },
    [this, selected, stamps, dim, serial](char ib, sceneView *, const scenePicks &p) {
      if(stamps->changed() || GModel::current()->getSerial() != serial) {
        _say("The model changed during selection; select again.", true); return false;
      }
      if(ib == 'q') return false;
      std::vector<GEntity *> entities;
      if(dim == 0) entities.assign(p.vertices.begin(), p.vertices.end());
      if(dim == 1) entities.assign(p.edges.begin(), p.edges.end());
      if(dim == 2) entities.assign(p.faces.begin(), p.faces.end());
      for(GEntity *entity : entities) {
        auto it = std::find(selected->begin(), selected->end(), entity->tag());
        if(ib == 'l' && it == selected->end()) selected->push_back(entity->tag());
        if(ib == 'r' && it != selected->end()) selected->erase(it);
        entity->setSelection(ib == 'r' ? 0 : 1);
      }
      if(ib == 'u' && !selected->empty()) {
        if(auto e = GModel::current()->getEntityByTag(dim, selected->back())) e->setSelection(0);
        selected->pop_back();
      }
      if(ib == 'e') {
        dimension->value(dim); tags->value(tagText(*selected).c_str());
        _say(std::to_string(selected->size()) + " entities selected; assign a condition, load or material.");
        return false;
      }
      drawContext::global()->draw(); return true;
    },
    []() {
      if(!FlGui::available()) return;
      GModel::current()->setSelection(0); drawContext::global()->draw();
    }), FlGui::instance()->getCurrentOpenglWindow(), win);
}

void plateSolverWindow::selectAllSurfaces()
{
  if(modelBusy()) return;
  if(sceneTool::owner() == win) sceneTool::stop();
  GModel *model = GModel::current();
  if(_state->listedModel != model->getSerial()) refresh();
  std::vector<int> selected;
  model->setSelection(0);
  for(auto it = model->firstFace(); it != model->lastFace(); ++it) {
    selected.push_back((*it)->tag());
    (*it)->setSelection(1);
  }
  std::sort(selected.begin(), selected.end());
  dimension->value(2);
  tags->value(tagText(selected).c_str());
  groups->deselect();
  _state->listedModel = model->getSerial();
  _say(selected.empty() ? "The current model has no surfaces." :
       std::to_string(selected.size()) +
       " surfaces selected. Choose a material, then click Assign to surfaces.");
  drawContext::global()->draw();
}

void plateSolverWindow::selectGroup()
{
  if(modelBusy()) return;
  if(_state->listedModel != GModel::current()->getSerial()) { refresh(); return; }
  int index = groups->value() - 1;
  if(index < 0 || index >= (int)_state->physicals.size()) return;
  const auto &p = _state->physicals[index];
  if(p.dim > 2) { _say("The plate solver assigns point, curve and surface groups.", true); return; }
  dimension->value(p.dim); tags->value(tagText(p.entities).c_str());
  GModel::current()->setSelection(0);
  for(int tag : p.entities)
    if(auto entity = GModel::current()->getEntityByTag(p.dim, tag)) entity->setSelection(1);
  drawContext::global()->draw();
}

bool plateSolverWindow::assign(int dim, const std::vector<int> &entities,
                               const std::string &name)
{
  modelLock lock(modelLock::ifFree);
  if(!lock) return false;
  std::string error;
  if(!mech::assignPhysical(GModel::current(), dim, entities, name, error)) {
    _say(error, true); return false;
  }
  invalidate();
  CTX::instance()->entityColorsChanged();
  _say("Assigned " + name + " to " + std::to_string(entities.size()) + " entities." +
       (name == "free" ? " Existing support groups still apply; remove them to release an entity." : ""));
  return true;
}

void plateSolverWindow::assignCondition()
{
  auto entities = _tags(); if(entities.empty()) return;
  std::string name = condition->text();
  if(condition->value() >= 9) {
    if(!std::isfinite(loadValue->value())) { _say("The force must be finite.", true); return; }
    std::ostringstream s; s.precision(17); s << loadValue->value(); name += s.str();
  }
  if(assign(dimension->value(), entities, name)) refresh();
}

void plateSolverWindow::chooseMaterial()
{
  int index = material->value();
  if(index < 0 || index >= (int)_state->materials.size()) return;
  const auto &m = _state->materials[index];
  materialName->value(m.name.c_str()); young->value(m.young);
  poisson->value(m.poisson); density->value(m.density);
  if(!_state->modal.modes.empty() && _state->modalOptions.fallbackMaterial != m.name) {
    _dropModes();
    _say("Default material changed. Compute vibration modes again.");
    colorMesh();
  }
}

bool plateSolverWindow::storeMaterial()
{
  mech::Material m;
  m.name = materialName->value(); m.young = young->value();
  m.poisson = poisson->value(); m.density = density->value();
  if(m.name.empty() || m.name.find_first_of("/:|\n\r\t") != std::string::npos ||
     !std::isfinite(m.young) || m.young <= 0 || !std::isfinite(m.poisson) ||
     m.poisson <= -1 || m.poisson >= .5 || !std::isfinite(m.density) || m.density < 0) {
    _say("Material: a name, E > 0, -1 < nu < 0.5 and density >= 0 are required.", true); return false;
  }
  auto &db = _state->materials;
  auto it = std::find_if(db.begin(), db.end(), [&](const mech::Material &a) { return a.name == m.name; });
  if(it != db.end() && it->young == m.young && it->poisson == m.poisson && it->density == m.density)
    return true;
  invalidate();
  int index = it == db.end() ? db.size() : it - db.begin();
  if(it == db.end()) db.push_back(m); else *it = m;
  material->clear(); for(const auto &entry : db) material->add(entry.name.c_str());
  material->value(index);
  _say("Material " + m.name + " stored for this solver session."); return true;
}

void plateSolverWindow::assignMaterial()
{
  if(modelBusy()) return;
  if(dimension->value() != 2) { _say("Choose Surfaces and select the material's surface tags.", true); return; }
  auto entities = _tags(); if(entities.empty() || !storeMaterial()) return;
  if(assign(2, entities, "material:" + std::string(materialName->value()))) refresh();
}

void plateSolverWindow::removeGroup()
{
  if(_state->listedModel != GModel::current()->getSerial()) { refresh(); return; }
  {
    modelLock lock(modelLock::ifFree); if(!lock) return;
    int index = groups->value() - 1;
    if(index < 0 || index >= (int)_state->physicals.size()) return;
    auto p = _state->physicals[index];
    std::string error;
    if(!mech::removePhysical(GModel::current(), p.dim, p.tag, error)) { _say(error, true); return; }
    invalidate(); CTX::instance()->entityColorsChanged();
    _say("Removed physical group " + p.name + ".");
  }
  refresh();
}

void plateSolverWindow::colorMesh()
{
  const int modes[] = {1, 2, 0};
  opt_mesh_color_carousel(0, GMSH_SET | GMSH_GUI, modes[color->value()]);
  // The undeformed reference stays visible as a wireframe while the result
  // is deformed: its solid faces would otherwise hide the colored result.
  const bool showResultSurface = _state->valid &&
    (deformed->value() || resultField->value() > 0) &&
    GModel::current() == _state->solution.mesh.model &&
    GModel::current()->getSerial() == _state->serial;
  PView *mode = _state->modeView();
  const bool showMode = mode && mode->getOptions()->visible &&
    GModel::current() == _state->modal.mesh.model &&
    GModel::current()->getSerial() == _state->modalSerial;
  opt_mesh_surface_faces(0, GMSH_SET | GMSH_GUI, showResultSurface || showMode ? 0 : 1);
  opt_mesh_surface_edges(0, GMSH_SET | GMSH_GUI, 1);
  drawContext::global()->draw();
}

bool plateSolverWindow::compute()
{
  modelLock lock(modelLock::ifFree); if(!lock) return false;
  if(!storeMaterial()) return false;
  if(sceneTool::owner() == win) sceneTool::stop();
  invalidate(); _dropViews();
  _say("Assembling and solving MITC shell elements...");
  _state->form->deactivate(); win->redraw(); Fl::flush();
  mech::Solution result;
  std::string error;
  bool ok = false;
  const auto settings = options(*this);
  const auto database = _state->materials;
  try {
    matgmsh::sayShellErrors(GModel::current(), "Plate/Shell solver");
    ok = mech::solve(GModel::current(), settings, database, result, error);
  }
  catch(const std::exception &e) { error = e.what(); }
  catch(const std::string &e) { error = e; }
  catch(...) { error = "Unexpected solver error; see the message console."; }
  if(!FlGui::available()) return false;
  _state->form->activate(); saveButton->deactivate();
  if(!ok) { _say(error.empty() ? "The solve failed; see the message console." : error, true); return false; }
  _state->solution = std::move(result);
  _state->serial = GModel::current()->getSerial();
  _state->valid = true; saveButton->activate();
  const auto &r = _state->solution.report;
  std::ostringstream s; s.precision(5);
  s << r.nodes << " nodes, " << r.triangles << " triangles, " << r.quadrangles
    << " quads; max |u| = " << r.maxDisplacement << " " << (units->value() ? "m" : "mm")
    << "; max von Mises = " << r.maxVonMises * 1.e-6 << " MPa"
    << "; relative residual " << r.residual << ", backward error " << r.backwardError
    << ". Assembly " << r.assemblySeconds
    << " s, solve " << r.solveSeconds << " s.";
  s << "\nReaction [N] = (" << r.reactionForce[0] << ", " << r.reactionForce[1]
    << ", " << r.reactionForce[2] << "); force balance " << r.forceBalance
    << ", moment balance " << r.momentBalance << ".";
  if(r.defaultThicknessElements) s << " Fallback thickness on " << r.defaultThicknessElements << " elements.";
  for(const auto &warning : r.warnings) { s << '\n' << warning; Msg::Warning("Plate/Shell solver: %s", warning.c_str()); }
  if(!mech::publish(_state->solution, _state->views, error)) s << "\nView export: " << error;
  const char *names[] = {"MITC von Mises envelope [MPa]",
    "MITC von Mises top [MPa]", "MITC von Mises bottom [MPa]"};
  for(int tag : _state->views)
    if(PView *v = PView::getViewByTag(tag))
      for(int i = 0; i < 3; ++i)
        if(v->getData()->getName() == names[i]) _state->stressTags[i] = tag;
  _say(s.str());
  FlGui::instance()->updateViews(true); display();
  return true;
}

bool plateSolverWindow::_currentResult()
{
  if(!_state->valid) return false;
  if(GModel::current() != _state->solution.mesh.model ||
     GModel::current()->getSerial() != _state->serial ||
     !sameOptions(options(*this), _state->solution.options)) {
    invalidate(); return false;
  }
  mech::Mesh mesh;
  std::string error;
  if(!mech::readMesh(GModel::current(), _state->solution.options, mesh, error) ||
     !sameMesh(mesh, _state->solution.mesh)) {
    invalidate();
    _say("Mesh, physical groups or thickness changed. Compute again before saving.", true);
    return false;
  }
  return true;
}

bool plateSolverWindow::save(const std::string &name)
{
  if(modelBusy() || !_currentResult()) return false;
  std::string file = name;
  if(file.empty()) {
    if(!fileChooser(FILE_CHOOSER_CREATE, "Save displacements and stresses", "*.msh", "results.msh")) return false;
    file = fileChooserGetName(1);
  }
  // File choosers process events: recheck after one, too.
  if(!FlGui::available() || file.empty()) return false;
  modelLock lock(modelLock::ifFree); if(!lock || !_currentResult()) return false;
  const auto dot = file.find_last_of('.'), slash = file.find_last_of("/\\");
  if(dot == std::string::npos || (slash != std::string::npos && dot <= slash))
    file += ".msh";
  std::string error;
  if(!mech::writeDisplacements(_state->solution, file, error)) { _say(error, true); return false; }
  if(!mech::writeReport(_state->solution, file + ".json", error)) {
    _say("Displacements and element stresses saved to " + file + "; could not save the material/solver report: " + error, true);
    return false;
  }
  _say("Saved nodal displacements and element stresses to " + file + " and material/solver report to " + file + ".json");
  return true;
}

// A presentation copy has its own coordinates: no model nodes are moved and
// no reference to a mutable view index can be redirected after deleting views.
// Keep TRI3/QUAD4 cells and constant element stresses, including at junctions.
int plateSolverWindow::_stressDisplay(int field, double factor)
{
  State &s = *_state;
  if(s.deformedStressTag >= 0 && s.deformedStressField == field &&
     s.deformedStressFactor == factor && PView::getViewByTag(s.deformedStressTag))
    return s.deformedStressTag;
  const auto &result = s.solution;
  const std::vector<double> *fields[] = {&result.elementVonMises,
    &result.elementVonMisesTop, &result.elementVonMisesBottom};
  if(field < 0 || field > 2 || fields[field]->size() != result.mesh.elements.size())
    return -1;
  std::unique_ptr<PViewDataList> data(new PViewDataList());
  const char *names[] = {"MITC von Mises envelope, deformed [MPa]",
    "MITC von Mises top, deformed [MPa]", "MITC von Mises bottom, deformed [MPa]"};
  data->setName(names[field]);
  for(std::size_t i = 0; i < result.mesh.elements.size(); ++i) {
    const auto &e = result.mesh.elements[i];
    std::vector<double> *cell = data->incrementList(1,
      e.nodes.size() == 3 ? TYPE_TRI : TYPE_QUA);
    for(int k = 0; k < 3; ++k)
      for(std::size_t n : e.nodes) {
        double x = result.mesh.xyz[n][k] + factor * result.displacement[3 * n + k];
        if(!std::isfinite(x)) {
          _say("Deformation scale produces non-finite display coordinates.", true);
          return -1;
        }
        cell->push_back(x);
      }
    for(std::size_t n = 0; n < e.nodes.size(); ++n)
      cell->push_back((*fields[field])[i] * 1.e-6);
  }
  // Global post-processing smoothing must not silently average stress across
  // neighboring elements or across material/junction boundaries. Restore it
  // before returning; finalize performs no GUI event processing.
  struct KeepSmoothing {
    int saved = CTX::instance()->post.smooth;
    KeepSmoothing() { CTX::instance()->post.smooth = 0; }
    ~KeepSmoothing() { CTX::instance()->post.smooth = saved; }
  };
  { KeepSmoothing keep; data->finalize(); }
  if(s.deformedStressTag >= 0) {
    if(PView *v = PView::getViewByTag(s.deformedStressTag)) delete v;
    s.views.erase(std::remove(s.views.begin(), s.views.end(), s.deformedStressTag), s.views.end());
  }
  PView *view = new PView(data.release());
  s.deformedStressTag = view->getTag();
  s.deformedStressField = field; s.deformedStressFactor = factor;
  s.views.push_back(s.deformedStressTag);
  FlGui::instance()->updateViews(true);
  return s.deformedStressTag;
}

void plateSolverWindow::display()
{
  if(!_state->valid) { colorMesh(); return; }
  if(GModel::current() != _state->solution.mesh.model ||
     GModel::current()->getSerial() != _state->serial) {
    invalidate(); return;
  }
  if(!std::isfinite(deformationScale->value())) { colorMesh(); return; }
  int selected = -1;
  if(resultField->value() == 0 && !_state->views.empty()) {
    PView *v = PView::getViewByTag(_state->views.front()); if(!v) return;
    selected = v->getTag();
    auto opts = v->getOptions();
    opts->vectorType = deformed->value() ? PViewOptions::Displacement : PViewOptions::Arrow;
    opts->displacementFactor = deformationScale->value();
    v->setChanged(true);
  }
  else if(resultField->value() > 0) {
    int field = resultField->value() - 1;
    selected = deformed->value() ? _stressDisplay(field, deformationScale->value()) :
                                  _state->stressTags[field];
  }
  if(selected < 0 || !PView::getViewByTag(selected)) {
    _say("The selected result field is unavailable; compute again.", true); return;
  }
  hideMode();
  for(int tag : _state->views)
    if(PView *v = PView::getViewByTag(tag))
      opt_view_visible(v->getIndex(), GMSH_SET | GMSH_GUI, tag == selected);
  colorMesh();
}

#endif
