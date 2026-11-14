// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <algorithm>
#include <cstdio>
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
    if(v["Tolerance"].size()) s += ", tolerance " + v["Tolerance"];
    return s;
  }
  if(f.kind == "recognize")
    return v["Shapes"].empty() ? "all the shapes" : v["Shapes"];
  return "";
}

// what a field of a feature means when it is empty
static const char *emptyField(const scriptFeature &f, const std::string &name)
{
  if(name == "Surfaces" && f.kind == "heal")
    return "Empty: all the triangulations as read";
  if(name == "Surfaces" && f.kind == "classify")
    return "Empty: all the triangulations as read";
  if(name == "Shapes") return "Empty: all the shapes";
  if(name == "Curve angle")
    return "Empty: Pi, the curves not split where they turn";
  if(name == "Tolerance" && f.kind == "heal")
    return "Empty: proposed from the distances between the free edges, "
           "between the cracks and the gaps between parts (see the report)";
  if(name == "Tolerance")
    return "Empty: Geometry.DiscreteTolerance times the size of the "
           "triangulations (planes, spheres, cylinders, cones and tori "
           "within it split smooth surfaces into faces)";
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
  PView *v = new PView(data);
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

class modelerWindow;
static modelerWindow *theModeler = nullptr;

class modelerWindow {
private:
  paletteWindow *_win;
  Fl_Button *_suppress, *_remove;
  Fl_Hold_Browser *_history;
  Fl_Scroll *_fields;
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
    scriptClassifySurfaces(scriptFile(), "40 * Pi / 180", "", "");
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
    m->_open = line > 0 ? m->_shown[line - 1] : -1;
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
        "triangulations, and orient them"},
       {"Classify", _classify_cb, nullptr,
        "Split the triangulations into faces where their normals turn and "
        "where they leave a plane, a sphere, a cylinder, a cone or a torus, "
        "with their curves and the volumes they bound"},
       {"Recognize", _recognize_cb, nullptr,
        "Make the faces on planes, spheres, cylinders, cones and tori exact"},
       {nullptr, nullptr, nullptr, nullptr}},
      {{"Union", _tool_cb, "boolean_union", nullptr},
       {"Cut", _tool_cb, "boolean_difference", nullptr},
       {"Common", _tool_cb, "boolean_intersection", nullptr},
       {"Fillet", _tool_cb, "fillet", nullptr},
       {nullptr, nullptr, nullptr, nullptr}}};
    int y = WB;
    const int lw = 8 * FL_NORMAL_SIZE;
    const int bw = (width - lw - 7 * WB) / 5;
    for(int r = 0; r < 3; r++) {
      Fl_Group *row = new Fl_Group(0, y, width, BH);
      Fl_Box *label = new Fl_Box(WB, y, lw, BH, rows[r]);
      label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
      label->labelfont(FL_BOLD);
      for(int i = 0; i < 5 && tools[r][i].label; i++) {
        Fl_Button *b = new Fl_Button(2 * WB + lw + i * (bw + WB), y, bw, BH,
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
      Fl_Box *space = new Fl_Box(width - WB, y, WB, BH);
      row->resizable(space);
      row->end();
      y += BH + WB;
    }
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
    _fields = new Fl_Scroll(WB, y + hh, width - 2 * WB, fh - BH - WB);
    _fields->type(Fl_Scroll::VERTICAL);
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
