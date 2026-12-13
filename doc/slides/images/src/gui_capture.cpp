// Captures of the Gmsh 5 GUI for the overview slides (doc/slides): SCENE=boolean
// (examples/boolean/boolean.geo, meshed, with its parameters), SCENE=first
// (file.geo of demos/first.zip, meshed) or
// SCENE=inductor (the ONELAB inductor model solved by GetDP). Built like
// doc/texinfo/images/make_gui_screenshots.cpp
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/fl_draw.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/Fl_Image_Surface.H>
#include "gmsh.h"
#include "FlGui.h"
#include "graphicWindow.h"
#include "onelabGroup.h"

static void pumpFor(double sec)
{
  auto t0 = std::chrono::steady_clock::now();
  while(std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() < sec)
    Fl::wait(0.05);
}

int main(int argc, char **argv)
{
  std::string out = argc > 1 ? argv[1] : "shot.png";
  std::string scene = getenv("SCENE") ? getenv("SCENE") : "boolean";
  gmsh::initialize(0, nullptr, false);
  gmsh::option::setNumber("General.FltkColorScheme", 0);
  gmsh::option::setNumber("General.ColorScheme", 0);
  gmsh::option::setNumber("General.SystemMenuBar", 0);
  gmsh::option::setNumber("General.GraphicsWidth", 1000);
  gmsh::option::setNumber("General.GraphicsHeight", 640);
  gmsh::option::setNumber("General.MenuWidth", 300);
  gmsh::option::setNumber("General.MessageHeight", 0);
  gmsh::option::setNumber("General.SmallAxes", 1);
  gmsh::option::setNumber("General.Trackball", 0);
  if(scene == "first") {
    gmsh::open("file.geo");
    gmsh::model::mesh::generate(2);
    gmsh::option::setNumber("Mesh.SurfaceFaces", 1);
    gmsh::option::setNumber("Geometry.PointNumbers", 1);
    gmsh::option::setNumber("Geometry.CurveNumbers", 1);
  }
  else if(scene == "boolean") {
    gmsh::open("boolean.geo");
    gmsh::model::mesh::generate(2);
    gmsh::option::setNumber("Mesh.SurfaceFaces", 1);
  }
  else {
    gmsh::option::setString("Solver.Executable0", getenv("GETDP"));
    gmsh::option::setString("Solver.Name0", "GetDP");
    gmsh::open(scene == "machine" ? "EM/pmsm.pro" : "Inductor/inductor.pro");
  }
  gmsh::fltk::initialize();
  FlGui *g = FlGui::instance();
  Fl_Window *m = g->graph[0]->getWindow();
  pumpFor(1.);
  if(scene == "inductor") {
    gmsh::onelab::setNumber("Input/00FE model", {1}); // the 3D model
    gmsh::onelab::run(); // the default client, GetDP, on the model
    gmsh::option::setNumber("Mesh.SurfaceEdges", 0);
    gmsh::option::setNumber("Mesh.VolumeEdges", 0);
    gmsh::option::setNumber("Mesh.SurfaceFaces", 0);
    gmsh::option::setNumber("Geometry.Points", 0);
    pumpFor(1.);
    gmsh::option::setNumber("General.RotationX", 300);
    gmsh::option::setNumber("General.RotationY", 0);
    gmsh::option::setNumber("General.RotationZ", 330);
    for(auto a : {"X", "Y", "Z"}) gmsh::option::setNumber(std::string("General.Scale") + a, 2.6);
    gmsh::option::setNumber("General.TranslationX", atof(getenv("TX") ? getenv("TX") : "0"));
    gmsh::option::setNumber("General.TranslationY", atof(getenv("TY") ? getenv("TY") : "0"));
  }
  else if(scene == "machine") {
    gmsh::onelab::setNumber("Input/20Number of poles in FE model", {8});
    gmsh::onelab::run();
    // |b| filled (MathEval on b), with the flux lines (iso-az) in black over it
    std::vector<int> tags;
    gmsh::view::getTags(tags);
    int ib = -1, iaz = -1;
    for(std::size_t i = 0; i < tags.size(); i++) {
      std::string n;
      gmsh::option::getString("View[" + std::to_string(i) + "].Name", n);
      gmsh::option::setNumber("View[" + std::to_string(i) + "].Visible", 0);
      if(n == "b") ib = i;
      if(n == "az") iaz = i;
    }
    gmsh::plugin::setNumber("MathEval", "View", ib);
    gmsh::plugin::setString("MathEval", "Expression0", "Sqrt(v0^2+v1^2+v2^2)");
    gmsh::plugin::run("MathEval");
    FILE *f = fopen("machine.opt", "w");
    fprintf(f, "n = PostProcessing.NbViews - 1;\n"
               "View[n].Name = \"|b| (T)\"; View[n].IntervalsType = 3; View[n].NbIso = 40;\n"
               "View[%d].Visible = 1; View[%d].IntervalsType = 1; View[%d].NbIso = 14;\n"
               "View[%d].ShowScale = 0; View[%d].ColorTable = {Black};\n"
               "View[%d].LineWidth = 1;\n"
               "Mesh.SurfaceEdges = 0; Mesh.SurfaceFaces = 0; Mesh.Lines = 0;\n"
               "Geometry.Points = 0; Geometry.Curves = 0;\n"
               "General.ScaleX = 0.82; General.ScaleY = 0.82; General.ScaleZ = 0.82;\n"
               "General.TranslationY = 0.012;\n", iaz, iaz, iaz, iaz, iaz, iaz);
    fclose(f);
    gmsh::merge("machine.opt");
    pumpFor(1.);
  }
  else if(scene != "first") {
    gmsh::option::setNumber("General.RotationX", 300);
    gmsh::option::setNumber("General.RotationY", 0);
    gmsh::option::setNumber("General.RotationZ", 330);
  }
  gmsh::graphics::draw();
  pumpFor(2.);
  m->redraw();
  pumpFor(2.);
  Fl_RGB_Image *img = fl_capture_window(m, 0, 0, m->w(), m->h());
  if(img) { fl_write_png(out.c_str(), img); delete img; }
  gmsh::finalize();
  return 0;
}
