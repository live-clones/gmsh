// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <FL/Fl.H>
#include <FL/Fl_Tabs.H>
#include <algorithm>
#include "FlGui.h"
#include "accentTabs.h"
#include "drawContext.h"
#include "clippingWindow.h"
#include "paletteWindow.h"
#include "PView.h"
#include "PViewOptions.h"
#include "GModel.h"
#include "Context.h"

static void clip_num_cb(Fl_Widget *w, void *data)
{
  FlGui::instance()->clipping->resetBrowser();
}

// adjusting says the user is still choosing the value (dragging, typing,
// scrolling) and that the fast representation should be drawn
static void clip_update(bool adjusting);

// no event says that typing a value is over: the full representation is put
// back a moment after the last change (or at once with Enter)
static void clip_settle_cb(void *) { clip_update(false); }

// a drag ends with a release, which the input does not get when the button
// comes up outside the window: the full representation comes back as soon as
// no button is down any more
static void clip_drag_cb(void *)
{
  if(Fl::pushed())
    Fl::repeat_timeout(0.1, clip_drag_cb);
  else
    clip_update(false);
}

// is the user still choosing the value (a drag, a scroll, a keystroke other
// than Enter)?
static bool clip_adjusting()
{
  switch(Fl::event()) {
  case FL_DRAG:
  case FL_MOUSEWHEEL:
  case FL_PASTE: return true;
  case FL_KEYBOARD:
    return Fl::event_key() != FL_Enter && Fl::event_key() != FL_KP_Enter;
  default: return false;
  }
}

static void clip_update_cb(Fl_Widget *w, void *data)
{
  clip_update(clip_adjusting());
}

static void clip_update(bool adjusting)
{
  if(!FlGui::available()) return; // a timer firing after the GUI is gone
  if(FlGui::instance()->clipping->group[0]->visible()) { // plane tab
    int idx = FlGui::instance()->clipping->choice->value();
    CTX::instance()->geom.clip &= ~(1 << idx);
    CTX::instance()->mesh.clip &= ~(1 << idx);
    for(std::size_t i = 0; i < PView::list.size(); i++)
      PView::list[i]->getOptions()->clip &= ~(1 << idx);
    for(int i = 0; i < FlGui::instance()->clipping->browser->size(); i++) {
      if(FlGui::instance()->clipping->browser->selected(i + 1)) {
        if(i == 0)
          CTX::instance()->geom.clip |= (1 << idx);
        else if(i == 1)
          CTX::instance()->mesh.clip |= (1 << idx);
        else if(i - 2 < (int)PView::list.size())
          PView::list[i - 2]->getOptions()->clip |= (1 << idx);
      }
    }
    for(int j = 0; j < 4; j++)
      CTX::instance()->clipPlane[idx][j] =
        FlGui::instance()->clipping->plane[j]->value();
    FlGui::instance()->clipping->fillBoxValuesFromPlaneValues();
  }
  else { // box tab
    CTX::instance()->geom.clip = 0;
    CTX::instance()->mesh.clip = 0;
    for(std::size_t i = 0; i < PView::list.size(); i++)
      PView::list[i]->getOptions()->clip = 0;
    for(int i = 0; i < FlGui::instance()->clipping->browser->size(); i++) {
      if(FlGui::instance()->clipping->browser->selected(i + 1)) {
        for(int idx = 0; idx < 6; idx++) {
          if(i == 0)
            CTX::instance()->geom.clip |= (1 << idx);
          else if(i == 1)
            CTX::instance()->mesh.clip |= (1 << idx);
          else if(i - 2 < (int)PView::list.size())
            PView::list[i - 2]->getOptions()->clip |= (1 << idx);
        }
      }
    }
    double c[3] = {FlGui::instance()->clipping->box[0]->value(),
                   FlGui::instance()->clipping->box[1]->value(),
                   FlGui::instance()->clipping->box[2]->value()};
    double d[3] = {FlGui::instance()->clipping->box[3]->value(),
                   FlGui::instance()->clipping->box[4]->value(),
                   FlGui::instance()->clipping->box[5]->value()};
    // left
    CTX::instance()->clipPlane[0][0] = 1.;
    CTX::instance()->clipPlane[0][1] = 0.;
    CTX::instance()->clipPlane[0][2] = 0.;
    CTX::instance()->clipPlane[0][3] = -c[0] + d[0] / 2.;
    // top
    CTX::instance()->clipPlane[1][0] = 0.;
    CTX::instance()->clipPlane[1][1] = 1.;
    CTX::instance()->clipPlane[1][2] = 0.;
    CTX::instance()->clipPlane[1][3] = -c[1] + d[1] / 2.;
    // near
    CTX::instance()->clipPlane[2][0] = 0.;
    CTX::instance()->clipPlane[2][1] = 0.;
    CTX::instance()->clipPlane[2][2] = 1.;
    CTX::instance()->clipPlane[2][3] = -c[2] + d[2] / 2.;
    // right
    CTX::instance()->clipPlane[3][0] = -1.;
    CTX::instance()->clipPlane[3][1] = 0.;
    CTX::instance()->clipPlane[3][2] = 0.;
    CTX::instance()->clipPlane[3][3] = c[0] + d[0] / 2.;
    // bottom
    CTX::instance()->clipPlane[4][0] = 0.;
    CTX::instance()->clipPlane[4][1] = -1.;
    CTX::instance()->clipPlane[4][2] = 0.;
    CTX::instance()->clipPlane[4][3] = c[1] + d[1] / 2.;
    // far
    CTX::instance()->clipPlane[5][0] = 0.;
    CTX::instance()->clipPlane[5][1] = 0.;
    CTX::instance()->clipPlane[5][2] = -1.;
    CTX::instance()->clipPlane[5][3] = c[2] + d[2] / 2.;

    int idx = FlGui::instance()->clipping->choice->value();
    for(int j = 0; j < 4; j++)
      FlGui::instance()->clipping->plane[j]->value(
        CTX::instance()->clipPlane[idx][j]);
  }

  // what the user asks for (the context holds what is being drawn with,
  // which differs while a value is chosen)
  int wantCapping = FlGui::instance()->clipping->butt[0]->value();
  // capping excludes whole element mode
  if(wantCapping) FlGui::instance()->clipping->butt[1]->value(0);
  int wantWhole = FlGui::instance()->clipping->butt[1]->value();
  int wantIntersecting = FlGui::instance()->clipping->butt[2]->value();
  int wantOnlyVolume = FlGui::instance()->clipping->butt[3]->value();

  CTX::instance()->clipCapping = wantCapping;
  CTX::instance()->clipWholeElements = wantWhole;
  CTX::instance()->clipOnlyDrawIntersectingVolume = wantIntersecting;
  CTX::instance()->clipOnlyVolume = wantOnlyVolume;

  // nothing to rebuild from here: what the planes add is rebuilt from its
  // own token, and checkClipPlanesChanged() handles the one exception

  // while the toggles still hold what was asked for
  FlGui::instance()->clipping->activateButtons();

  // while the value is chosen OpenGL alone clips: whole element mode and
  // capping (which walk every 3D element) are put aside until it settles
  if(adjusting) {
    CTX::instance()->clipWholeElements = 0;
    CTX::instance()->clipCapping = 0;
  }

  // a typed or scrolled value settles on its own; a drag when the button is
  // released, wherever it is
  Fl::remove_timeout(clip_settle_cb);
  Fl::remove_timeout(clip_drag_cb);
  if(adjusting)
    Fl::add_timeout(Fl::event() == FL_DRAG ? 0.1 : 0.5,
                    Fl::event() == FL_DRAG ? clip_drag_cb : clip_settle_cb);

  FlGui::instance()->clipping->updateCount();
  // the bounding box shown while a value is adjusted, then as
  // General.DrawBoundingBoxes has it
  static int saved = -1;
  if(adjusting) {
    if(saved < 0) saved = CTX::instance()->drawBBox;
    CTX::instance()->drawBBox = 1;
  }
  else if(saved >= 0) {
    CTX::instance()->drawBBox = saved;
    saved = -1;
  }
  drawContext::global()->draw();
}

// another tab: shown, not applied (the box would rewrite the six planes, the
// planes tab one of them), until a value or a target is changed there
static void clip_tab_cb(Fl_Widget *w, void *data)
{
  FlGui::instance()->clipping->fillBoxValuesFromPlaneValues();
  FlGui::instance()->clipping->updateCount();
}

static void clip_targets_cb(Fl_Widget *w, void *data)
{
  // the views follow the geometry and the mesh, always visible
  FlGui::instance()->clipping->targets->selectViews((const char *)data, 2);
  clip_update(false);
}

static void clip_invert_cb(Fl_Widget *w, void *data)
{
  for(int i = 0; i < 4; i++)
    FlGui::instance()->clipping->plane[i]->value(
      -FlGui::instance()->clipping->plane[i]->value());
  clip_update_cb(nullptr, nullptr);
}

static void clip_reset_cb(Fl_Widget *w, void *data)
{
  CTX::instance()->geom.clip = 0;
  CTX::instance()->mesh.clip = 0;
  for(std::size_t index = 0; index < PView::list.size(); index++)
    PView::list[index]->getOptions()->clip = 0;

  // Warning: for consistency these reset values should match the
  // default values for the associated options
  for(int i = 0; i < 6; i++)
    for(int j = 0; j < 4; j++) CTX::instance()->clipPlane[i][j] = 0.;
  CTX::instance()->clipPlane[0][0] = 1.;
  CTX::instance()->clipPlane[1][1] = 1.;
  CTX::instance()->clipPlane[2][2] = 1.;
  CTX::instance()->clipPlane[3][0] = -1.;
  CTX::instance()->clipPlane[4][1] = -1.;
  CTX::instance()->clipPlane[5][2] = -1.;
  CTX::instance()->clipPlane[3][3] = 1.;
  CTX::instance()->clipPlane[4][3] = 1.;
  CTX::instance()->clipPlane[5][3] = 1.;

  FlGui::instance()->clipping->resetBrowser();
  drawContext::global()->draw();
}

clippingWindow::clippingWindow(int deltaFontSize)
{
  FL_NORMAL_SIZE -= deltaFontSize;

  static Fl_Menu_Item plane_number[] = {{"Plane 0", 0, nullptr},
                                        {"Plane 1", 0, nullptr},
                                        {"Plane 2", 0, nullptr},
                                        {"Plane 3", 0, nullptr},
                                        {"Plane 4", 0, nullptr},
                                        {"Plane 5", 0, nullptr},
                                        {nullptr}};

  int width = TW;
  int height = 9 * BH + 5 * WB;

  win = new paletteWindow(
    width, height, CTX::instance()->nonModalWindows ? true : false, "Clipping",
                          CTX::instance()->clipOffset);
  win->box(GMSH_WINDOW_BOX);

  // what the current plane (or the box) clips; the rest of the window is
  // built at the top and moved under the list by _placeTargets()
  targets = new targetList(WB, WB, width - 2 * WB, BH,
                           {"All", "Visible", "None"}, clip_targets_cb);
  browser = targets->browser;
  browser->callback(clip_update_cb);

  Fl_Tabs *o = new accentTabs(WB, WB, width - 2 * WB, height - 3 * WB - 3 * BH);
  {
    group[0] = new Fl_Group(WB, WB + BH, width - 2 * WB,
                            height - 3 * WB - 4 * BH, "Planes");

    choice = new Fl_Choice(2 * WB, 2 * WB + 1 * BH, IW, BH);
    choice->menu(plane_number);
    choice->callback(clip_num_cb);

    Fl_Button *invert =
      new Fl_Button(3 * WB + IW, 2 * WB + 1 * BH, BB, BH, "Invert");
    invert->callback(clip_invert_cb);
    invert->tooltip("Invert the orientation of the plane");

    // the coefficients of the plane, with what they are
    static const char *labels[4] = {"A (normal X)", "B (normal Y)",
                                    "C (normal Z)", "D (offset)"};
    for(int j = 0; j < 4; j++) {
      plane[j] =
        new Fl_Value_Input(2 * WB, 2 * WB + (2 + j) * BH, IW, BH, labels[j]);
      plane[j]->align(FL_ALIGN_RIGHT);
      plane[j]->callback(clip_update_cb);
      // also called on release and on Enter, changed or not, so that the full
      // scene comes back even if the value did not change
      plane[j]->when(FL_WHEN_CHANGED | FL_WHEN_RELEASE | FL_WHEN_ENTER_KEY |
                     FL_WHEN_NOT_CHANGED);
      plane[j]->tooltip("A * X + B * Y + C * Z + D = 0");
    }

    group[0]->end();
  }
  {
    group[1] = new Fl_Group(WB, WB + BH, width - 2 * WB,
                            height - 3 * WB - 4 * BH, "Box");
    group[1]->hide();

    // the center and the size of the box, X, Y and Z in columns: each line
    // of three is a row, which widens as one
    int x0 = 2 * WB + BB, w0 = width - 4 * WB - BB, cw = w0 / 3;
    static const char *rows[3] = {"", "Center", "Size"};
    static const char *xyz[3] = {"X", "Y", "Z"};
    for(int r = 0; r < 3; r++) {
      int y = 2 * WB + (1 + r) * BH;
      if(r) {
        Fl_Box *b = new Fl_Box(2 * WB, y, BB, BH, rows[r]);
        b->align(FL_ALIGN_INSIDE | FL_ALIGN_CENTER);
      }
      Fl_Group *row = new Fl_Group(x0, y, w0, BH);
      for(int c = 0; c < 3; c++) {
        int x = x0 + c * cw, w = (c < 2) ? cw : w0 - 2 * cw;
        if(!r) {
          Fl_Box *b = new Fl_Box(x, y, w, BH, xyz[c]);
          b->align(FL_ALIGN_INSIDE | FL_ALIGN_CENTER);
        }
        else
          box[3 * (r - 1) + c] = new Fl_Value_Input(x, y, w, BH);
      }
      row->end();
    }
    for(int i = 0; i < 6; i++) {
      box[i]->tooltip(i < 3 ? "Center of the box" : "Size of the box");
      box[i]->callback(clip_update_cb);
      box[i]->when(FL_WHEN_CHANGED | FL_WHEN_RELEASE | FL_WHEN_ENTER_KEY |
                   FL_WHEN_NOT_CHANGED);
    }

    group[1]->end();
  }
  o->callback(clip_tab_cb);
  o->end();

  // two columns: the volume-only options, active together, on the right
  int cw = (width - 3 * WB) / 2, cx = width - WB - cw;
  butt[0] = new Fl_Check_Button(WB, 3 * WB + 6 * BH, cw, BH, "Cap volumes");
  butt[0]->tooltip("General.ClipCapping");
  butt[1] =
    new Fl_Check_Button(WB, 3 * WB + 7 * BH, cw, BH, "Keep whole elements");
  butt[1]->tooltip("General.ClipWholeElements");
  butt[2] =
    new Fl_Check_Button(cx, 3 * WB + 6 * BH, cw, BH, "Only draw volume layer");
  butt[2]->tooltip("General.ClipOnlyDrawIntersectingVolume");
  butt[3] = new Fl_Check_Button(cx, 3 * WB + 7 * BH, cw, BH,
                                "Only clip volume elements");
  butt[3]->tooltip("General.ClipOnlyVolume");

  for(int i = 0; i < 4; i++) butt[i]->callback(clip_update_cb);

  {
    Fl_Button *o =
      new Fl_Button(width - BB - WB, height - BH - WB, BB, BH, "Reset");
    o->callback(clip_reset_cb);
  }

  win->end();
  _width = width;
  _targetsHeight = 0;
  activateButtons();
  resetBrowser();
  // as narrow as the option window, wider as the window is widened
  ((paletteWindow *)win)->followWidth(width / 2, width - 2 * WB);

  FL_NORMAL_SIZE += deltaFontSize;
}

void clippingWindow::activateButtons()
{
  if(CTX::instance()->clipCapping) {
    butt[1]->deactivate();
    butt[2]->deactivate();
    butt[3]->deactivate();
  }
  else {
    butt[1]->activate();
    if(CTX::instance()->clipWholeElements) {
      butt[2]->activate();
      butt[3]->activate();
    }
    else {
      butt[2]->deactivate();
      butt[3]->deactivate();
    }
  }
}

void clippingWindow::_placeTargets()
{
  // the list as tall as its entries, and what follows it below
  int h = targets->heightFor(browser->size()) + WB;
  int dy = h - _targetsHeight;
  if(dy) {
    for(int i = 0; i < win->children(); i++) {
      Fl_Widget *w = win->child(i);
      if(w != targets) w->position(w->x(), w->y() + dy);
    }
    _targetsHeight = h;
    int wh = win->h() + dy;
    ((paletteWindow *)win)->sizeRange(_width, wh, 0, wh);
    win->size(win->w(), wh);
  }
  targets->resize(WB, WB, win->w() - 2 * WB, h - WB);
}

void clippingWindow::updateCount()
{
  int n = targets->selectedCount();
  std::string str = group[0]->visible() ?
                      "Plane " + std::to_string(choice->value()) + " clips " :
                      "The box clips ";
  str += std::to_string(n) + " of " + std::to_string(browser->size());
  targets->count->copy_label(str.c_str());
}

void clippingWindow::resetBrowser()
{
  browser->clear();
  browser->add("Geometry");
  browser->add("Mesh");
  for(std::size_t i = 0; i < PView::list.size(); i++)
    browser->add(targetList::viewName(i).c_str());
  _placeTargets();

  int idx = choice->value();

  browser->deselect();
  for(int i = 0; i < browser->size(); i++) {
    if((i == 0 && CTX::instance()->geom.clip & (1 << idx)) ||
       (i == 1 && CTX::instance()->mesh.clip & (1 << idx)) ||
       (i > 1 && i - 2 < (int)PView::list.size() &&
        PView::list[i - 2]->getOptions()->clip & (1 << idx)))
      browser->select(i + 1);
  }

  for(int j = 0; j < 4; j++)
    plane[j]->value(CTX::instance()->clipPlane[idx][j]);

  for(int j = 0; j < 3; j++) {
    if(CTX::instance()->inputScrolling) plane[j]->step(0.01);
    plane[j]->minimum(-1.0);
    plane[j]->maximum(1.0);
  }
  double val1 = 0;
  for(int i = 0; i < 3; i++)
    val1 = std::max(val1, std::max(fabs(CTX::instance()->min[i]),
                                   fabs(CTX::instance()->max[i])));
  val1 *= 1.5;

  if(CTX::instance()->inputScrolling) plane[3]->step(val1 / 200., 1);
  plane[3]->minimum(-val1);
  plane[3]->maximum(val1);

  fillBoxValuesFromPlaneValues();

  for(int i = 0; i < 6; i++) {
    if(CTX::instance()->inputScrolling) box[i]->step(val1 / 200., 1);
    box[i]->minimum(-val1);
    box[i]->maximum(val1);
  }
  updateCount();
}

void clippingWindow::fillBoxValuesFromPlaneValues()
{
  double c[3] = {
    (-CTX::instance()->clipPlane[0][3] + CTX::instance()->clipPlane[3][3]) / 2.,
    (-CTX::instance()->clipPlane[1][3] + CTX::instance()->clipPlane[4][3]) / 2.,
    (-CTX::instance()->clipPlane[2][3] + CTX::instance()->clipPlane[5][3]) /
      2.};
  double d[3] = {
    CTX::instance()->clipPlane[0][3] + CTX::instance()->clipPlane[3][3],
    CTX::instance()->clipPlane[1][3] + CTX::instance()->clipPlane[4][3],
    CTX::instance()->clipPlane[2][3] + CTX::instance()->clipPlane[5][3]};
  box[0]->value(c[0]);
  box[1]->value(c[1]);
  box[2]->value(c[2]);
  box[3]->value(d[0]);
  box[4]->value(d[1]);
  box[5]->value(d[2]);
}

void clippingWindow::show()
{
  resetBrowser();
  win->show();
}
