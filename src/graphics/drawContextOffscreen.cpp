// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <cmath>
#include <cstring>
#include "GmshConfig.h"
#include "GmshMessage.h"
#include "Context.h"
#include "drawContextOffscreen.h"
#include "offscreenContext.h"
#include "stbStrings.h"
#include "glImmediate.h"
#include "glShader.h"

drawContextOffscreen::drawContextOffscreen()
  : _ctx(nullptr), _strings(nullptr), _fontId(-1), _fontSize(12), _width(0),
    _height(0), _scale(1.), _screen(false), _viewFromOptions(false),
    _previous(nullptr)
{
  _strings = new stbStrings;
  for(int i = 0; i < 16; i++) _frameView[i] = (i % 5) ? 0. : 1.;
}

drawContextOffscreen::~drawContextOffscreen()
{
  delete _ctx;
  delete _strings;
}

bool drawContextOffscreen::begin(int width, int height, double scale,
                                 bool screen, bool external)
{
  if(width < 1 || height < 1) return false;
  bool core = glShader::wanted();
  if(external) {
    // a program that fails to build leaves the fixed function pipeline, which
    // draws if the context of the caller has it
    GLint fbo = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &fbo);
    offscreenContext::useCurrent();
    if(core && glShader::available()) glShader::setWindowTarget(fbo);
  }
  else {
    if(!offscreenContext::makeCurrent(core)) return false;
    // a program that fails to build: the fixed function pipeline, in a
    // context of its own
    if(core && !glShader::available() && !offscreenContext::makeCurrent(false))
      return false;
    if(core && glShader::available()) glShader::setWindowTarget(0);
  }
  if(!screen && !glShader::beginPrintTarget(width, height)) {
    Msg::Error("Could not draw a picture of %dx%d pixels without a window",
               width, height);
    return false;
  }
  _width = width;
  _height = height;
  _scale = scale;
  _screen = screen;
  // the view of the options (a window takes it from them when it is made);
  // with the context current, as what the previous view holds (images) goes
  // with it. On the screen the view is reset in place: the scene of the web
  // page keeps a pointer to it
  if(!screen || !_ctx) {
    delete _ctx;
    _ctx = new drawContext();
  }
  else if(_viewFromOptions)
    _ctx->initView();
  _viewFromOptions = false;
  // line widths and point sizes in pixels of the screen, as on the desktop;
  // scaled in a picture
  glImmediate::pixelScale(screen ? 1. : scale);
  _previous = drawContext::global();
  drawContext::setGlobal(this);
  setPixelFactor(scale);
  // gl2ps takes the background of its page from the clear colour, before any
  // frame is drawn
  drawContext::setClearColor();
  return true;
}

void drawContextOffscreen::read(GLenum format, GLenum type, void *pixels)
{
  glShader::readPrintTarget(_width, _height, format, type, pixels);
}

void drawContextOffscreen::end()
{
  if(!_screen) glShader::endPrintTarget();
  glImmediate::pixelScale(1.);
  if(drawContext::global() == this) drawContext::setGlobal(_previous);
  _previous = nullptr;
}

// what openglWindow::draw() does for the whole scene
void drawContextOffscreen::drawCurrentOpenglWindow(bool make_current,
                                                  bool again)
{
  if(!_ctx) return;
  CTX *ctx = CTX::instance();
  _ctx->studioSample = 0;
  _ctx->invalidatePickCache();
  _ctx->viewport[0] = 0;
  _ctx->viewport[1] = 0;
  _ctx->viewport[2] = (int)(_width / _scale + 0.5);
  _ctx->viewport[3] = (int)(_height / _scale + 0.5);
  _ctx->setHighResolutionPixelFactor(_scale);
  gmshViewport(0, 0, _width, _height);
  setPixelFactor(_scale);

  drawContext::setClearColor();
  glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

  if(ctx->camera) {
    _ctx->initCameraMatrices(_frameView);
    _ctx->draw3d();
  }
  else {
    _ctx->draw3d();
    memcpy(_frameView, _ctx->model, sizeof(_frameView));
  }
  if(afterScene) afterScene(_width, _height);
  _ctx->draw2d();
  // all the frames of the studio shading, as a print of a window has them; on
  // the screen, they are added a few at a time (see drawStudioFrames())
  if(!_screen && glShader::enabled() && ctx->shading >= 1 &&
     ctx->studioSamples >= 2) {
    glImmediate::flush();
    flushString();
    _ctx->drawStudioFrames(1, _width, _height, _frameView);
    _ctx->studioSample = 0;
  }
  glImmediate::flush();
  flushString();
}

bool drawContextOffscreen::drawStudioFrames(double budget)
{
  CTX *ctx = CTX::instance();
  if(!_ctx || !_screen || !glShader::enabled() || ctx->shading < 1) return false;
  int n = ctx->studioSamples;
  if(_ctx->studioSample + 1 >= n) return false;
  gmshViewport(0, 0, _width, _height);
  setPixelFactor(_scale);
  if(!_ctx->drawStudioFrames(_ctx->studioSample + 1, _width, _height,
                             _frameView, budget))
    return false;
  return _ctx->studioSample + 1 < n;
}

int drawContextOffscreen::getFontSize()
{
  return CTX::instance()->fontSize > 0 ? CTX::instance()->fontSize : 12;
}

void drawContextOffscreen::setFont(int fontid, int fontsize)
{
  _fontId = fontid;
  _fontSize = fontsize;
  _strings->setFont(fontid, fontsize);
}

double drawContextOffscreen::getStringWidth(const char *str)
{
  return _strings->width(str);
}

int drawContextOffscreen::getStringHeight()
{
  return (int)std::ceil(_strings->height());
}

int drawContextOffscreen::getStringDescent()
{
  return (int)std::ceil(_strings->descent());
}

void drawContextOffscreen::drawString(const char *str)
{
  GLfloat pos[4];
  glGetFloatv(GL_CURRENT_RASTER_POSITION, pos);
  double win[3] = {pos[0], pos[1], pos[2]};
  drawString(str, win);
}

void drawContextOffscreen::drawString(const char *str, const double win[3])
{
  _strings->add(str, win, _fontId, _fontSize, stringHalo());
}

void drawContextOffscreen::flushString()
{
  _strings->flush(_scale);
}
