// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

// The Gmsh graphics in a Qt widget: the widget owns the OpenGL context, and
// gmsh::graphics::drawInCurrentContext() draws the scene in it. The view is
// set through the Gmsh options.

#include <QApplication>
#include <QMouseEvent>
#include <QOpenGLWidget>
#include <QSurfaceFormat>
#include <QWheelEvent>
#include <cmath>
#include <string>
#include <vector>
#include <gmsh.h>

class GmshWidget : public QOpenGLWidget {
public:
  QSize sizeHint() const override { return QSize(800, 600); }

protected:
  void paintGL() override
  {
    double s = devicePixelRatioF();
    gmsh::graphics::drawInCurrentContext((int)std::lround(width() * s),
                                         (int)std::lround(height() * s), s);
  }
  void mousePressEvent(QMouseEvent *e) override { _last = e->position(); }
  void mouseMoveEvent(QMouseEvent *e) override
  {
    // rotate with the left button
    if(!(e->buttons() & Qt::LeftButton)) return;
    QPointF d = e->position() - _last;
    _last = e->position();
    _add("General.RotationX", 0.5 * d.y());
    _add("General.RotationY", 0.5 * d.x());
    update();
  }
  void wheelEvent(QWheelEvent *e) override
  {
    // zoom with the wheel
    double f = std::pow(1.001, e->angleDelta().y());
    for(auto n : {"General.ScaleX", "General.ScaleY", "General.ScaleZ"}) {
      double v;
      gmsh::option::getNumber(n, v);
      gmsh::option::setNumber(n, v * f);
    }
    update();
  }

private:
  QPointF _last;
  void _add(const std::string &name, double delta)
  {
    double v;
    gmsh::option::getNumber(name, v);
    gmsh::option::setNumber(name, v + delta);
  }
};

int main(int argc, char **argv)
{
  // the default rendering pipeline of Gmsh needs OpenGL 3.3 core (set
  // "General.Shaders" to 0 to draw in a compatibility context instead)
  QSurfaceFormat format;
  format.setVersion(3, 3);
  format.setProfile(QSurfaceFormat::CoreProfile);
  format.setDepthBufferSize(24);
  format.setStencilBufferSize(8);
  QSurfaceFormat::setDefaultFormat(format);

  QApplication app(argc, argv);

  gmsh::initialize();
  if(argc > 1) {
    gmsh::open(argv[1]);
  }
  else {
    gmsh::model::occ::addBox(0, 0, 0, 1, 1, 1);
    gmsh::model::occ::addSphere(1.5, 0.5, 0.5, 0.5);
    gmsh::model::occ::synchronize();
    gmsh::model::mesh::generate(2);
    gmsh::option::setNumber("Mesh.SurfaceFaces", 1);
  }
  // rotate with the three angles instead of the trackball quaternion
  gmsh::option::setNumber("General.Trackball", 0);

  GmshWidget w;
  w.show();
  int ret = app.exec();
  gmsh::finalize();
  return ret;
}
