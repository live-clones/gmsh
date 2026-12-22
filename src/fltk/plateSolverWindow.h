// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
// See the LICENSE.txt file in the Gmsh root directory for license information.

#ifndef PLATE_SOLVER_WINDOW_H
#define PLATE_SOLVER_WINDOW_H

#include "GmshConfig.h"

#if defined(HAVE_MATGMSH) && defined(HAVE_POST) && defined(HAVE_EIGEN)
#define HAVE_PLATE_SOLVER

#include <string>
#include <vector>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Value_Input.H>

class GModel;

// A native tool window on the existing surface mesh. Assignments are Gmsh
// physical groups; the mechanics API also serves the command-line solver.
class plateSolverWindow {
public:
  Fl_Window *win;
  Fl_Choice *dimension, *condition, *material, *units, *backend, *color,
    *resultField, *modeChoice;
  Fl_Input *tags, *materialName, *thicknessView;
  Fl_Value_Input *loadValue, *young, *poisson, *density, *thickness,
    *drilling, *deformationScale;
  Fl_Hold_Browser *groups;
  Fl_Box *meshInfo, *status;
  Fl_Button *computeButton, *saveButton, *computeModesButton;
  Fl_Check_Button *deformed;

  plateSolverWindow(int deltaFontSize = 0);
  ~plateSolverWindow();
  void show();
  void refresh();
  void load(const std::string &file = "");
  void pick();
  void selectAllSurfaces();
  void selectGroup();
  bool assign(int dim, const std::vector<int> &entities,
              const std::string &name);
  void assignCondition();
  void assignMaterial();
  void removeGroup();
  void chooseMaterial();
  bool storeMaterial();
  bool compute();
  bool computeModes();
  bool selectMode(int index);
  void hideMode();
  void forgetModel(GModel *model);
  bool save(const std::string &file = "");
  void display();
  void colorMesh();
  void invalidate();
  bool hasSolution() const;
  std::string message() const;

private:
  struct State;
  State *_state;
  void _say(const std::string &message, bool error = false);
  void _dropViews();
  void _dropModes();
  void _syncModes();
  bool _currentModes();
  bool _displayMode(int index);
  static void _checkModeMesh(void *tool);
  bool _currentResult();
  int _stressDisplay(int field, double factor);
  std::vector<int> _tags();
};

#endif
#endif
