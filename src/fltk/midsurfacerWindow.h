// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MIDSURFACER_WINDOW_H
#define MIDSURFACER_WINDOW_H

#include "GmshConfig.h"

#if defined(HAVE_MATGMSH) && defined(HAVE_POST)
#define HAVE_MIDSURFACER

#include <string>
#include <utility>
#include <vector>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Value_Input.H>

class GModel;
namespace matgmsh_native {
struct RunOption;
struct RunOptions;
}

// The mid-surface of a thin-walled solid, one stage of the pipeline of
// contrib/MatGmsh at a time, with the options of gmshMat and of
// Plugin(MatGmsh) (see matgmsh_native::RunOptions: the same names, defaults
// and validation; the stages are those of matgmsh_native::runChain):
//
//   1. skin        the surface mesh the medial axis is computed from
//   2. medial axis the raw MAT, with its certificate
//   3. filter      the MAT without its wings and its thin sheets
//   4. extension   every branch at once: the flat ones in their plane, the
//                  others by a band along their free boundary, all cut
//                  together by the skin and by each other
//   5. mesh        the extended MAT in a discrete model of its own, meshed by
//                  Grazer (Mesh.Algorithm 12, on its triangulation). An
//                  existing triangulated mid-surface can start here.
//
// Each stage has its parameters, a button that runs it, a line that says what
// it gave and a view of its result. A button also runs the earlier stages
// that are missing or out of date; the raw MAT is kept (see
// matgmsh_native::Session), so that the filter and the extension run again
// without a new tetrahedrization.
class midsurfacerWindow {
public:
  enum { Skin, Raw, Filter, Extension, Mesh, NumStages };
  // more views: the raw MAT colored by the angle of its branches, the branch
  // selected, of the extension the surfaces that extend the branches before
  // they are cut and their pieces after, and the local thickness of the MAT
  // on the extended MAT and on the mesh of the mid-surface
  enum {
    Angles = NumStages,
    Selected,
    Surfaces,
    Pieces,
    Thickness,
    MeshThickness,
    NumViews
  };
  Fl_Window *win;
  Fl_Value_Input *thickness, *meshSize, *threshold, *length, *branchReach;
  Fl_Value_Input *layers, *surfaceSize;
  // the branches of the MAT, filtered or extended (one is shown alone)
  Fl_Hold_Browser *browser;
  Fl_Button *reset, *saveAs, *meshOpen;
#if defined(HAVE_EIGEN)
  Fl_Button *computeModesButton;
  Fl_Choice *modeChoice;
  Fl_Box *modeStatus;
  bool computeModes();
  void syncModes(GModel *model, const Fl_Choice &choices);
#endif
  // the filter removes the wing branches of the raw MAT whole: the branches
  // that touch its free boundary and are seen under less than the angle
  Fl_Check_Button *branches, *angles, *repairSkin, *protectWalls, *localTrim;
  // what makes the mid-surface: the MAT, the CAD, or the CAD then the MAT
  // (see matgmsh_native::Construction)
  Fl_Choice *construction;
  // the junction lines of the raw MAT as curves of the mid-surface model
  Fl_Check_Button *rawLines;
  // the elements of the mesh of the mid-surface: triangles, or quadrangles
  // (quad-dominant)
  Fl_Choice *elements;
  // with quadrangles: rows of quadrangles around the circular holes (see
  // MidSurfaceOptions::holeRows)
  Fl_Check_Button *holeRows;
  // the points at the ends of a curve shorter than the shortest edge made one
  // (MidSurfaceOptions::mergePoints)
  Fl_Check_Button *mergePoints;
  // a curve along each bend of the mid-surface (MidSurfaceOptions::bendLines)
  Fl_Check_Button *bendLines;
  Fl_Check_Button *centerWalls;
  // the extension first flattens the cusps of the walls that stay under the
  // flat branches standing on them (see flattenCusps)
  Fl_Check_Button *cusps;
  // the planes of the flat branches kept within what their branches own of
  // the solid (see MidSurfaceOptions::ownedExtension)
  Fl_Check_Button *owned;
  // the extended MAT and the mesh of the mid-surface colored by the local
  // thickness of the MAT (twice the radius of its ball), or by branch
  Fl_Check_Button *byThickness;
  Fl_Value_Input *angle;
  Fl_Button *push[NumStages];
  Fl_Box *status[NumStages];
  Fl_Check_Button *visible[NumStages];
  // the field of each option of the table that the window offers (see
  // matgmsh_native::runOptions), its default value given by the table
  std::vector<std::pair<const matgmsh_native::RunOption *, Fl_Widget *> > fields;
  // the options of the fields, over the defaults of the table (see
  // matgmsh_native::runOptionsOfNumbers), for the stages up to the one
  // given, and validated for them (see matgmsh_native::validRunOptions; not
  // for a negative stage), false with what is wrong
  bool options(matgmsh_native::RunOptions &o, std::string &error, int stage) const;

  midsurfacerWindow(int deltaFontSize = 0);
  ~midsurfacerWindow();
  void show();
  // runs the stage, after the earlier ones that are missing or out of date
  bool run(int stage);
  // shows or hides the skin mesh or the view of a stage, as its box says
  void display(int stage, bool draw = true);
  // a parameter of the filter changed: filters again if it was filtered
  void update();
  // shows the raw MAT colored by the angle of its branches, or the filtered
  // MAT again, as the box says
  void showAngles();
  // the branch chosen in the list is shown alone
  void selectBranch();
  // extends every branch of the filtered MAT at once (filtered first if it
  // is not)
  void extend();
  // takes the extension back: the filtered MAT again
  void resetExtension();
  // saves the MAT as it is now, with its branches and classified edges, in the
  // file given or in one asked for
  void save(const std::string &name = "");
  // puts the extended MAT (extended first if it is not) in a discrete model
  // of its own, made current, and meshes it
  void meshMidSurface();
  // Mesh an existing triangulated mid-surface without extracting a MAT.
  void meshOpenMidSurface();

private:
  struct State;
  State *_state;
  bool _skin();
  void _say(int stage, const std::string &text, const std::string &more = "");
  void _view(int stage);
  void _listBranches(bool reset);
  void _restoreFilter();
  bool _extend(bool force);
  bool _extendAll(std::string &what);
  void _forget(int fromStage);
  void _showOnly(int stage);
  // the mid-surface model deleted (its mesh is that of a MAT gone)
  void _dropMid();
  // the skin and the mesh of the mid-surface shown as their boxes say
  void _showModels();
  void _showMesh(const std::string &details);
  // the view of the local thickness on the extended MAT
  void _thicknessView();
};

#endif

#endif
