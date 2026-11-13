// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include "GmshConfig.h"

#if defined(HAVE_LIBCURL)

#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <curl/curl.h>
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Input_Choice.H>
#include <FL/Fl_Multiline_Input.H>
#include <FL/Fl_Return_Button.H>
#include <FL/Fl_Secret_Input.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Text_Display.H>
#if !defined(WIN32)
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif
#include "FlGui.h"
#include "drawContext.h"
#include "fileDialogs.h"
#include "onelabGroup.h"
#include "paletteWindow.h"
#include "windowPlacement.h"
#include "assistantWindow.h"
#include "Actions.h"
#include "Assistant.h"
#include "Context.h"
#include "GmshMessage.h"
#include "OS.h"

// The settings of the assistant: its provider and model, the source of Gmsh
// given to it, and the user's key, kept here, in memory (gone with Gmsh), and
// in the file of the settings (private to the user) only if the user asks
// for it. The key is sent only to the provider, in the header of its
// requests: never to Gmsh's options, scripts or messages.
static std::string provider = "openai", model, key;
static bool remembered = false;

static std::string settingsFile()
{
  return CTX::instance()->homeDir + ".gmsh-assistant";
}

static void loadSettings()
{
  static bool loaded = false;
  if(loaded) return;
  loaded = true;
  FILE *fp = Fopen(settingsFile().c_str(), "rb");
  if(!fp) return;
  std::string text;
  char buf[4096];
  for(std::size_t n; (n = fread(buf, 1, sizeof(buf), fp));) text.append(buf, n);
  fclose(fp);
  std::size_t start = 0;
  while(start < text.size()) {
    std::size_t end = text.find('\n', start);
    if(end == std::string::npos) end = text.size();
    std::string line = text.substr(start, end - start);
    start = end + 1;
    std::size_t i = line.find(' ');
    if(i == std::string::npos) continue;
    std::string k = line.substr(0, i), v = line.substr(i + 1);
    if(k == "provider" && assistantFindProvider(v))
      provider = v;
    else if(k == "model")
      model = v;
    else if(k == "source")
      assistantSetSource(v);
    else if(k == "key" && v.size()) {
      key = v;
      remembered = true;
    }
  }
}

static void saveSettings()
{
  std::string text = "provider " + provider + "\nmodel " + model +
                     "\nsource " + assistantSource() + "\n";
  if(remembered && key.size()) text += "key " + key + "\n";
  std::string f = settingsFile();
#if defined(WIN32)
  // (in the folder of the user's application data)
  FILE *fp = Fopen(f.c_str(), "wb");
  bool ok = fp && fwrite(text.data(), 1, text.size(), fp) == text.size();
  if(fp) fclose(fp);
#else
  // (readable by the user alone, made so if it was not)
  int fd = open(f.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
  bool ok = fd >= 0 && fchmod(fd, 0600) == 0 &&
            write(fd, text.data(), text.size()) == (ssize_t)text.size();
  if(fd >= 0) close(fd);
#endif
  if(!ok) Msg::Error("Could not write the settings of the assistant in '%s'",
                     f.c_str());
}

// A request to the provider (a GET if body is empty), made while the
// interface runs, its transfer polled from the event loop: done(status,
// answer, error) when it ends; deleted, it stops
class providerRequest {
public:
  typedef std::function<void(long status, const std::string &answer,
                             const std::string &error)>
    doneFunction;

private:
  CURLM *_multi = nullptr;
  CURL *_easy = nullptr;
  curl_slist *_headers = nullptr;
  std::string _body, _answer;
  doneFunction _done;
  static std::size_t _write(char *p, std::size_t size, std::size_t n,
                            void *data)
  {
    ((std::string *)data)->append(p, size * n);
    return size * n;
  }
  void _end()
  {
    Fl::remove_timeout(_poll, this);
    if(_multi && _easy) curl_multi_remove_handle(_multi, _easy);
    if(_easy) curl_easy_cleanup(_easy);
    if(_multi) curl_multi_cleanup(_multi);
    if(_headers) curl_slist_free_all(_headers);
    _multi = nullptr;
    _easy = nullptr;
    _headers = nullptr;
  }
  static void _poll(void *data)
  {
    providerRequest *r = (providerRequest *)data;
    int running = 0;
    CURLMcode m = curl_multi_perform(r->_multi, &running);
    if(m == CURLM_OK && running) {
      Fl::repeat_timeout(0.05, _poll, data);
      return;
    }
    long status = 0;
    std::string error;
    if(m != CURLM_OK)
      error = curl_multi_strerror(m);
    else {
      int n;
      CURLMsg *msg = curl_multi_info_read(r->_multi, &n);
      if(msg && msg->msg == CURLMSG_DONE && msg->data.result != CURLE_OK)
        error = curl_easy_strerror(msg->data.result);
      curl_easy_getinfo(r->_easy, CURLINFO_RESPONSE_CODE, &status);
    }
    // (done may delete the request)
    doneFunction done = std::move(r->_done);
    std::string answer = std::move(r->_answer);
    r->_end();
    done(status, answer, error);
  }

public:
  providerRequest(const std::string &url, const std::string &k,
                  const std::string &body, doneFunction done)
    : _body(body), _done(done)
  {
    static bool initialized = curl_global_init(CURL_GLOBAL_DEFAULT) == 0;
    (void)initialized;
    _multi = curl_multi_init();
    _easy = curl_easy_init();
    curl_easy_setopt(_easy, CURLOPT_URL, url.c_str());
    _headers =
      curl_slist_append(nullptr, ("Authorization: Bearer " + k).c_str());
    if(_body.size()) {
      _headers = curl_slist_append(_headers, "Content-Type: application/json");
      curl_easy_setopt(_easy, CURLOPT_POSTFIELDS, _body.c_str());
      curl_easy_setopt(_easy, CURLOPT_POSTFIELDSIZE_LARGE,
                       (curl_off_t)_body.size());
    }
    curl_easy_setopt(_easy, CURLOPT_HTTPHEADER, _headers);
    curl_easy_setopt(_easy, CURLOPT_WRITEFUNCTION, _write);
    curl_easy_setopt(_easy, CURLOPT_WRITEDATA, &_answer);
    curl_easy_setopt(_easy, CURLOPT_CONNECTTIMEOUT, 30L);
    curl_easy_setopt(_easy, CURLOPT_NOSIGNAL, 1L);
    curl_multi_add_handle(_multi, _easy);
    Fl::add_timeout(0.01, _poll, this);
  }
  ~providerRequest() { _end(); }
};

static std::string providerLabel()
{
  const assistantProvider *p = assistantFindProvider(provider);
  return p ? p->label : provider;
}

// a label of a menu as Fl_Menu_::add() reads it, as it is
static std::string menuLabel(const std::string &label)
{
  std::string s;
  for(char c : label) {
    if(c == '/' || c == '\\' || c == '&' || c == '_') s += '\\';
    s += c;
  }
  return s;
}

// The dialog of the key: the provider, the key (tested by listing the models
// it gives), the model, and whether the key is remembered
class keyDialog {
private:
  Fl_Double_Window *_win;
  Fl_Choice *_provider;
  Fl_Secret_Input *_key;
  Fl_Input_Choice *_model;
  Fl_Check_Button *_remember;
  Fl_Box *_status;
  std::unique_ptr<providerRequest> _test;
  std::string _note;
  void _tell(const std::string &text, bool error = false)
  {
    _note = text;
    _status->label(_note.c_str());
    _status->labelcolor(error ? FL_RED : FL_FOREGROUND_COLOR);
    _status->redraw();
  }
  std::string _providerName()
  {
    int i = _provider->value();
    return i >= 0 && i < (int)assistantProviders().size() ?
             assistantProviders()[i].name :
             provider;
  }
  static void _test_cb(Fl_Widget *w, void *data)
  {
    keyDialog *d = (keyDialog *)data;
    std::string k = d->_key->value(), name = d->_providerName();
    if(k.empty()) return d->_tell("No key to test", true);
    const assistantProvider *p = assistantFindProvider(name);
    d->_tell("Asking " + p->label + "...");
    d->_test.reset(new providerRequest(
      p->models, k, "",
      [d, name, p](long status, const std::string &answer,
                   const std::string &error) {
        if(error.size())
          return d->_tell("No answer from " + p->label + ": " + error, true);
        std::string e = assistantError(name, status, answer);
        if(e.size()) return d->_tell(e, true);
        std::vector<std::string> models = assistantModels(answer);
        std::string chosen = d->_model->value();
        d->_model->clear();
        for(auto &m : models) d->_model->add(menuLabel(m).c_str());
        if(chosen.empty() && models.size()) d->_model->value(models[0].c_str());
        d->_tell("Key accepted: " + std::to_string(models.size()) + " models");
      }));
  }
  static void _forget_cb(Fl_Widget *w, void *data)
  {
    keyDialog *d = (keyDialog *)data;
    key.clear();
    remembered = false;
    saveSettings();
    d->_key->value("");
    d->_remember->value(0);
    d->_tell("Key forgotten");
    Msg::StatusBar(true, "Assistant key forgotten");
  }
  static void _save_cb(Fl_Widget *w, void *data)
  {
    keyDialog *d = (keyDialog *)data;
    d->_test.reset();
    provider = d->_providerName();
    model = d->_model->value();
    key = d->_key->value();
    remembered = d->_remember->value();
    saveSettings();
    d->_win->hide();
    if(key.empty())
      Msg::StatusBar(true, "No assistant key");
    else
      Msg::StatusBar(true, "Assistant key set (%s%s%s%s)",
                     providerLabel().c_str(), model.size() ? ", " : "",
                     model.c_str(), remembered ? ", remembered" : "");
  }
  static void _cancel_cb(Fl_Widget *w, void *data)
  {
    keyDialog *d = (keyDialog *)data;
    d->_test.reset();
    d->_win->hide();
  }

public:
  keyDialog()
  {
    int lw = 6 * FL_NORMAL_SIZE, width = lw + IW + BB + 4 * WB;
    int height = 7 * BH + 6 * WB;
    Fl_Group::current(nullptr);
    _win = new Fl_Double_Window(width, height, "Assistant key");
    _win->box(GMSH_WINDOW_BOX);
    _win->set_modal();
    _win->callback(_cancel_cb, this);
    int x = WB + lw, y = WB, w = IW + BB + WB;
    _provider = new Fl_Choice(x, y, w, BH, "Provider");
    for(auto &p : assistantProviders()) _provider->add(menuLabel(p.label).c_str());
    y += BH + WB;
    _key = new Fl_Secret_Input(x, y, IW, BH, "Key");
    _key->tooltip("Kept in memory, sent only to the provider");
    Fl_Button *test = new Fl_Button(x + IW + WB, y, BB, BH, "Test");
    test->tooltip("List the models the key gives");
    test->callback(_test_cb, this);
    y += BH + WB;
    _model = new Fl_Input_Choice(x, y, w, BH, "Model");
    y += BH + WB;
    _remember = new Fl_Check_Button(x, y, w, BH, "Remember on this computer");
    _remember->copy_tooltip(
      ("In " + settingsFile() + ", readable by you alone").c_str());
    y += BH + WB;
    _status = new Fl_Box(WB, y, width - 2 * WB, 2 * BH);
    _status->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_WRAP);
    y += 2 * BH + WB;
    Fl_Button *forget = new Fl_Button(WB, y, BB, BH, "Forget");
    forget->callback(_forget_cb, this);
    Fl_Button *cancel =
      new Fl_Button(width - 2 * BB - 2 * WB, y, BB, BH, "Cancel");
    cancel->callback(_cancel_cb, this);
    Fl_Return_Button *save =
      new Fl_Return_Button(width - BB - WB, y, BB, BH, "Save");
    save->callback(_save_cb, this);
    _win->end();
  }
  void show()
  {
    for(std::size_t i = 0; i < assistantProviders().size(); i++)
      if(assistantProviders()[i].name == provider) _provider->value(i);
    _key->value(key.c_str());
    _model->clear();
    if(model.size()) _model->add(menuLabel(model).c_str());
    _model->value(model.c_str());
    _remember->value(remembered);
    _tell("");
    centerWindow(_win);
    _win->show();
  }
};

void showAssistantKey()
{
  loadSettings();
  static keyDialog *d = nullptr;
  if(!d) d = new keyDialog();
  d->show();
}

// the message typed: sent with Enter, a new line with Shift+Enter
class messageInput : public Fl_Multiline_Input {
public:
  messageInput(int x, int y, int w, int h) : Fl_Multiline_Input(x, y, w, h) {}
  int handle(int event) override
  {
    if(event == FL_KEYBOARD &&
       (Fl::event_key() == FL_Enter || Fl::event_key() == FL_KP_Enter) &&
       !Fl::event_shift()) {
      do_callback();
      return 1;
    }
    return Fl_Multiline_Input::handle(event);
  }
};

// The window of the assistant: the conversation, the message typed, the
// source of Gmsh given to it; a tool window, docked in the main window (see
// toolDock.h)
class assistantWindow {
private:
  paletteWindow *_win;
  Fl_Text_Display *_display;
  Fl_Text_Buffer *_text, *_style;
  messageInput *_input;
  Fl_Input *_source;
  Fl_Button *_send;
  Fl_Text_Display::Style_Table_Entry _styles[5];
  std::unique_ptr<providerRequest> _request;
  // the conversation under way (a new one, or stopped: the answers of the
  // last one are not taken)
  int _turn = 0;
  void _busy(bool busy)
  {
    _send->label(busy ? "Stop" : "Send");
    _send->redraw();
  }
  // the model shown again, as after an action of its menus (see runItem())
  static void _refresh(int changes)
  {
    if(!FlGui::available()) return;
    if(changes & ActionViewsChanged) FlGui::instance()->updateViews(true);
    if(changes & ActionModelChanged) FlGui::instance()->resetVisibility();
    FlGui::instance()->updateStatistics();
    drawContext::global()->draw();
  }
  void _next()
  {
    const assistantProvider *p = assistantFindProvider(provider);
    int turn = _turn;
    _busy(true);
    _request.reset(new providerRequest(
      p->responses, key, assistantRequest(provider, model),
      [this, p, turn](long status, const std::string &answer,
                      const std::string &error) {
        std::vector<assistantShown> shown;
        std::vector<assistantCall> calls;
        bool more = false;
        if(error.size())
          shown.push_back({"error", "No answer from " + p->label + ": " + error,
                           ""});
        else
          more = assistantAnswer(status, answer, shown, calls);
        show(shown);
        int changes = 0;
        bool modified = false;
        for(auto &c : calls) {
          shown.clear();
          std::string refused;
          if(c.modifies && FlGui::instance()->onelab->isBusy())
            refused = "Gmsh is busy (a model is checked or computed): try "
                      "again later";
          assistantRun(c, shown, refused);
          show(shown);
          changes |= c.changes;
          modified |= c.modifies;
        }
        if(modified) _refresh(changes);
        // (stopped while the tools ran)
        if(turn != _turn) return;
        if(more)
          _next();
        else
          _busy(false);
      }));
  }
  void _send_message()
  {
    if(_request && _send->label() == std::string("Stop")) {
      _stop();
      return;
    }
    std::string text = _input->value();
    if(text.find_first_not_of(" \t\r\n") == std::string::npos) return;
    if(key.empty() || model.empty()) {
      showAssistantKey();
      return;
    }
    _input->value("");
    _turn++;
    std::vector<assistantShown> shown;
    assistantAsk(text, shown);
    show(shown);
    _next();
  }
  void _stop()
  {
    _turn++;
    _request.reset();
    _busy(false);
    show({{"note", "Stopped", ""}});
  }
  static void _send_cb(Fl_Widget *w, void *data)
  {
    ((assistantWindow *)data)->_send_message();
  }
  static void _new_cb(Fl_Widget *w, void *data)
  {
    assistantWindow *a = (assistantWindow *)data;
    if(a->_request) a->_stop();
    assistantClear();
    a->_text->text("");
    a->_style->text("");
  }
  static void _key_cb(Fl_Widget *w, void *data) { showAssistantKey(); }
  void _setSource(const std::string &root)
  {
    if(root.size() && StatFile(root + "/CMakeLists.txt")) {
      show({{"error", "Not the source of Gmsh: " + root, ""}});
      _source->value(assistantSource().c_str());
      return;
    }
    assistantSetSource(root);
    _source->value(root.c_str());
    saveSettings();
  }
  static void _source_cb(Fl_Widget *w, void *data)
  {
    assistantWindow *a = (assistantWindow *)data;
    a->_setSource(a->_source->value());
  }
  static void _browse_cb(Fl_Widget *w, void *data)
  {
    assistantWindow *a = (assistantWindow *)data;
    if(fileChooser(FILE_CHOOSER_DIRECTORY, "Source of Gmsh", ""))
      a->_setSource(fileChooserGetName(1));
  }
  static void _close_cb(Fl_Widget *w, void *data)
  {
    ((assistantWindow *)data)->_win->hide();
  }

public:
  assistantWindow()
  {
    int width = 40 * FL_NORMAL_SIZE, height = 44 * FL_NORMAL_SIZE;
    int ih = 4 * FL_NORMAL_SIZE, lw = 5 * FL_NORMAL_SIZE;
    int bottom = ih + 2 * BH + 4 * WB;
    Fl_Group::current(nullptr);
    _win = new paletteWindow(width, height,
                             CTX::instance()->nonModalWindows ? true : false,
                             "Assistant");
    _win->box(GMSH_WINDOW_BOX);
    _win->callback(_close_cb, this);
    _text = new Fl_Text_Buffer();
    _style = new Fl_Text_Buffer();
    _display = new Fl_Text_Display(WB, WB, width - 2 * WB, height - bottom - WB);
    _display->buffer(_text);
    _display->wrap_mode(Fl_Text_Display::WRAP_AT_BOUNDS, 0);
    int y = height - bottom + WB;
    _input = new messageInput(WB, y, width - 2 * WB, ih);
    _input->wrap(1);
    _input->tooltip("Enter sends it, Shift+Enter starts a new line");
    _input->callback(_send_cb, this);
    _input->when(FL_WHEN_NEVER);
    y += ih + WB;
    // (the rows of the source and of the buttons, narrow enough for the dock:
    // the field of the source and the space before Send take what the width
    // of the window adds)
    int bw = 6 * FL_NORMAL_SIZE, sw = width - lw - BH - 3 * WB;
    Fl_Group *row = new Fl_Group(0, y, width, BH);
    _source = new Fl_Input(WB + lw, y, sw, BH, "Source");
    _source->tooltip("The source of Gmsh the assistant reads (none if empty)");
    _source->callback(_source_cb, this);
    _source->when(FL_WHEN_ENTER_KEY | FL_WHEN_RELEASE);
    Fl_Button *browse = new Fl_Button(WB + lw + sw + WB, y, BH, BH, "...");
    browse->tooltip("Choose the folder of the source of Gmsh");
    browse->callback(_browse_cb, this);
    row->resizable(_source);
    row->end();
    y += BH + WB;
    Fl_Group *buttons = new Fl_Group(0, y, width, BH);
    Fl_Button *fresh = new Fl_Button(WB, y, bw, BH, "New");
    fresh->tooltip("A new conversation");
    fresh->callback(_new_cb, this);
    Fl_Button *k = new Fl_Button(WB + bw + WB, y, bw, BH, "Key...");
    k->tooltip("The key of the provider of the models, and the model");
    k->callback(_key_cb, this);
    Fl_Box *space = new Fl_Box(WB + 2 * bw + 2 * WB, y, width - 3 * bw - 4 * WB, BH);
    _send = new Fl_Button(width - bw - WB, y, bw, BH, "Send");
    _send->callback(_send_cb, this);
    buttons->resizable(space);
    buttons->end();
    _win->resizable(_display);
    _win->sizeRange(TW, bottom + 8 * FL_NORMAL_SIZE);
    _win->end();
    // (the first time on the desktop: in the middle of the screen)
    centerWindow(_win);
    colors();
  }
  paletteWindow *win() const { return _win; }
  // the colors of the kinds of messages, those of the light or dark scheme
  void colors()
  {
    bool dark = CTX::instance()->guiDark;
#if defined(WIN32)
    Fl_Font mono = FL_COURIER;
#else
    Fl_Font mono = FL_SCREEN;
#endif
    Fl_Fontsize size = FL_NORMAL_SIZE;
    Fl_Color user =
      dark ? fl_rgb_color(0x56, 0x9c, 0xd6) : fl_rgb_color(0x00, 0x50, 0xc0);
    Fl_Color tool =
      dark ? fl_rgb_color(0x9a, 0x9a, 0x9a) : fl_rgb_color(0x60, 0x60, 0x60);
    Fl_Color error =
      dark ? fl_rgb_color(0xf4, 0x87, 0x71) : fl_rgb_color(0xc0, 0x20, 0x20);
    Fl_Text_Display::Style_Table_Entry styles[5] = {
      {FL_FOREGROUND_COLOR, FL_HELVETICA, size}, // the assistant
      {user, FL_HELVETICA_BOLD, size}, // the user
      {tool, FL_HELVETICA_ITALIC, size}, // a tool, a note
      {tool, mono, size}, // the commands of a tool
      {error, FL_HELVETICA, size}}; // an error
    for(int i = 0; i < 5; i++) _styles[i] = styles[i];
    _display->highlight_data(_style, _styles, 5, 'A', nullptr, nullptr);
    _display->redraw();
  }
  // messages added to the conversation, as text
  void show(const std::vector<assistantShown> &shown)
  {
    auto add = [&](const std::string &text, char style) {
      _text->append(text.c_str());
      _style->append(std::string(text.size(), style).c_str());
    };
    for(auto &s : shown) {
      if(_text->length()) add("\n", 'A');
      char style = s.kind == "assistant" ? 'A' :
                   s.kind == "user"      ? 'B' :
                   s.kind == "error" || s.kind == "tool failed" ? 'E' :
                                                                  'C';
      add(s.text + "\n", style);
      if(s.code.size()) add(s.code + "\n", 'D');
    }
    _display->insert_position(_text->length());
    _display->show_insert_position();
  }
  void show()
  {
    _source->value(assistantSource().c_str());
    _win->show();
    _input->take_focus();
  }
};

void showAssistant()
{
  loadSettings();
  static assistantWindow *a = nullptr;
  if(!a)
    a = new assistantWindow();
  else
    a->colors();
  // (made after the GUI, and kept when a new GUI is made)
  FlGui::instance()->addToolWindow(a->win(), "assistant");
  a->show();
}

#else

void showAssistant() {}
void showAssistantKey() {}

#endif
