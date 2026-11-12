// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include "GmshConfig.h"
#include "Assistant.h"
#include "Actions.h"
#include "Context.h"
#include "GModel.h"
#include "GmshGlobal.h"
#include "GmshMessage.h"
#include "OS.h"
#include "OpenFile.h"
#include "StringUtils.h"
#include "scriptStringInterface.h"
#include "picojson.h"

namespace fs = std::filesystem;

const std::vector<assistantProvider> &assistantProviders()
{
  static const std::vector<assistantProvider> providers = {
    {"openai", "OpenAI", "https://api.openai.com/v1/models",
     "https://api.openai.com/v1/responses"},
  };
  return providers;
}

const assistantProvider *assistantFindProvider(const std::string &name)
{
  for(auto &p : assistantProviders())
    if(p.name == name) return &p;
  return nullptr;
}

// JSON as the provider reads it: UTF-8 (an invalid byte, of a file in
// another encoding, as U+FFFD), numbers as short as they read back
static int utf8Length(const std::string &t, std::size_t i)
{
  auto c = [&](std::size_t k) { return (unsigned char)t[k]; };
  auto cont = [&](std::size_t k, int lo = 0x80, int hi = 0xBF) {
    return k < t.size() && c(k) >= lo && c(k) <= hi;
  };
  unsigned char b = c(i);
  if(b < 0x80) return 1;
  if(b >= 0xC2 && b <= 0xDF) return cont(i + 1) ? 2 : 0;
  if(b >= 0xE0 && b <= 0xEF) {
    int lo = b == 0xE0 ? 0xA0 : 0x80, hi = b == 0xED ? 0x9F : 0xBF;
    return cont(i + 1, lo, hi) && cont(i + 2) ? 3 : 0;
  }
  if(b >= 0xF0 && b <= 0xF4) {
    int lo = b == 0xF0 ? 0x90 : 0x80, hi = b == 0xF4 ? 0x8F : 0xBF;
    return cont(i + 1, lo, hi) && cont(i + 2) && cont(i + 3) ? 4 : 0;
  }
  return 0;
}

static void writeString(std::string &s, const std::string &t)
{
  s += '"';
  for(std::size_t i = 0; i < t.size();) {
    int n = utf8Length(t, i);
    if(n != 1) {
      if(n) s.append(t, i, n);
      else s += "\\ufffd";
      i += n ? n : 1;
      continue;
    }
    char c = t[i++];
    switch(c) {
    case '"': s += "\\\""; break;
    case '\\': s += "\\\\"; break;
    case '\n': s += "\\n"; break;
    case '\r': s += "\\r"; break;
    case '\t': s += "\\t"; break;
    default:
      if((unsigned char)c < 0x20) {
        char b[8];
        snprintf(b, sizeof(b), "\\u%04x", c);
        s += b;
      }
      else
        s += c;
    }
  }
  s += '"';
}

static void write(std::string &s, const picojson::value &v)
{
  if(v.is<picojson::null>())
    s += "null";
  else if(v.is<bool>())
    s += v.get<bool>() ? "true" : "false";
  else if(v.is<double>()) {
    double d = v.get<double>();
    char b[32] = "null";
    double i;
    if(std::isfinite(d) && std::fabs(d) < 1e15 && std::modf(d, &i) == 0)
      snprintf(b, sizeof(b), "%.0f", d);
    else if(std::isfinite(d)) {
      for(int p = 1; p <= 17; p++) {
        snprintf(b, sizeof(b), "%.*g", p, d);
        if(strtod(b, nullptr) == d) break;
      }
    }
    s += b;
  }
  else if(v.is<std::string>())
    writeString(s, v.get<std::string>());
  else if(v.is<picojson::array>()) {
    s += '[';
    bool first = true;
    for(auto &x : v.get<picojson::array>()) {
      if(!first) s += ',';
      first = false;
      write(s, x);
    }
    s += ']';
  }
  else {
    s += '{';
    bool first = true;
    for(auto &x : v.get<picojson::object>()) {
      if(!first) s += ',';
      first = false;
      writeString(s, x.first);
      s += ':';
      write(s, x.second);
    }
    s += '}';
  }
}

static std::string json(const picojson::value &v)
{
  std::string s;
  write(s, v);
  return s;
}

// the first n bytes of t, not cutting a character
static std::string cut(const std::string &t, std::size_t n)
{
  if(t.size() <= n) return t;
  while(n > 0 && ((unsigned char)t[n] & 0xC0) == 0x80) n--;
  return t.substr(0, n);
}

using object = picojson::object;
using value = picojson::value;

static value number(double d) { return value(d); }

// the member k of v (null if v is not an object or has none), a string ("" if
// it is not one)
static const value &member(const value &v, const std::string &k)
{
  static const value none;
  if(!v.is<object>()) return none;
  auto i = v.get<object>().find(k);
  return i == v.get<object>().end() ? none : i->second;
}

static std::string str(const value &v)
{
  return v.is<std::string>() ? v.get<std::string>() : "";
}

// What the model is told of its job (the tools say what each does)
static const char *instructions =
  "You are the assistant of Gmsh, the finite element mesh generator, working "
  "for its user on the model open in its graphical interface. You act on the "
  "model only through your tools.\n"
  "- Geometry, physical groups, meshing constraints and options are commands "
  "of Gmsh's .geo language, added to the script of the model with add_geo. "
  "The commands of one call are read together: if they have an error, none "
  "of them is added and the errors are returned; correct them and call "
  "again.\n"
  "- Call get_model_state before changing a model you have not seen, and "
  "after changes whose tags you need: it gives the script, the entities, the "
  "physical groups, the mesh, and the geometry kernels Gmsh has here. The "
  "last SetFactory of the script applies: if OpenCASCADE is not available, "
  "set SetFactory(\"Built-in\") first and build with points, lines, curve "
  "loops, surfaces and extrusions.\n"
  "- Never use SystemCall or Exit.\n"
  "- Answer in the language of the user, briefly: say what you changed in "
  "the model, and what failed.";

static const char *sourceInstructions =
  "You have read-only access to the local source code of Gmsh with "
  "search_source and read_source.\n"
  "- Before concluding that a feature of Gmsh does not exist or is not "
  "supported, look for its implementation in the source.\n"
  "- For complex features, notably the geometry kernels and the boolean "
  "operations, prefer examining the source.\n"
  "- Do not assume that this version of Gmsh is exactly the official one.\n"
  "- Use the source to find the actual syntax of commands before trying them "
  "(the .geo language is read by src/parser/Gmsh.y; its examples are the .geo "
  "files). This Gmsh may have been built without parts of that source: the "
  "kernels of get_model_state are those it has.";

// The tools: name, description, parameters (a JSON schema, strict: all its
// properties required, those that may be left out null), whether it changes
// the model, and whether it reads the source
struct assistantTool {
  const char *name, *description, *parameters;
  bool modifies, source;
};

static const char *noArguments =
  R"json({"type": "object", "properties": {}, "required": [],
      "additionalProperties": false})json";

static const std::vector<assistantTool> &tools()
{
  static const std::vector<assistantTool> t = {
    {"get_model_state",
     "The current model: its file, its script (the end of it if it is long), "
     "its numbers of entities by dimension, its bounding box, physical groups "
     "and mesh, and the geometry kernels Gmsh has here.",
     noArguments, false, false},
    {"add_geo",
     "Add commands of the .geo language to the script of the model, read "
     "together: {added: true}, or {added: false} with the error messages, and "
     "nothing added.",
     R"json({"type": "object", "additionalProperties": false,
         "required": ["commands"],
         "properties": {"commands": {"type": "string", "description":
           "One or more commands of the .geo language, separated by new lines"}}})json",
     true, false},
    {"undo_last",
     "Remove the last command added to the script of the model, and read the "
     "script again.",
     noArguments, true, false},
    {"mesh",
     "Mesh the model up to a dimension (1: the curves, 2: the surfaces, 3: the "
     "volumes): the numbers of nodes and elements.",
     R"json({"type": "object", "additionalProperties": false,
         "required": ["dimension"],
         "properties": {"dimension": {"type": "integer", "enum": [1, 2, 3]}}})json",
     true, false},
    {"search_source",
     "Search the source of Gmsh (C++, the parser of the .geo language, CMake, "
     "Python, .geo files, the documentation) for a text: the files, the "
     "numbers and the text of the lines that have it, Gmsh itself (src, api) "
     "first.",
     R"json({"type": "object", "additionalProperties": false,
         "required": ["query", "path", "max_results"],
         "properties": {
           "query": {"type": "string", "description": "The text searched, as it is (not a regular expression); case-insensitive if it has no capitals"},
           "path": {"type": ["string", "null"], "description": "A directory or a file to search in, relative to the root of the source (e.g. src/parser), or null for all of it"},
           "max_results": {"type": ["integer", "null"], "description": "The most lines given (50 if null, at most 200)"}}})json",
     false, true},
    {"read_source",
     "Read lines of a file of the source of Gmsh, numbered, at most 400 at "
     "once (its total_lines say how many it has), or the entries of a "
     "directory.",
     R"json({"type": "object", "additionalProperties": false,
         "required": ["path", "start_line", "end_line"],
         "properties": {
           "path": {"type": "string", "description": "The file or directory, relative to the root of the source (e.g. src/parser/Gmsh.y, or \"\" for the root)"},
           "start_line": {"type": ["integer", "null"], "description": "The first line (1 if null)"},
           "end_line": {"type": ["integer", "null"], "description": "The last line (start_line + 199 if null)"}}})json",
     false, true},
  };
  return t;
}

// The source of Gmsh, read only: the files of its programs (C++, the parser
// of the .geo language, CMake, Python, .geo, the documentation), not its
// hidden files (.git), searched outside its build directories and the
// repositories it holds; none outside it, symbolic links followed (as
// contrib/webapp/serve.py gives it to the web page)
namespace {

  struct refused {
    std::string why;
  };

  const std::size_t maxFile = 4 << 20, maxText = 64 << 10;
  const int maxResults = 200, maxFound = 300, maxLines = 400, maxLine = 2000;

  class sourceTree {
  private:
    fs::path _root;

  public:
    sourceTree(const std::string &root)
    {
      std::error_code ec;
      _root = fs::canonical(root, ec);
      if(ec) _root = fs::path(root);
    }
    std::string root() const { return _root.string(); }
    std::string relative(const fs::path &real) const
    {
      return real.lexically_relative(_root).generic_string();
    }
    static bool program(const std::string &name)
    {
      static const std::set<std::string> extensions = {
        ".c", ".cc",  ".cpp", ".cxx", ".h",     ".hh",   ".hpp", ".hxx",
        ".y", ".l",   ".py",  ".geo", ".cmake", ".texi", ".md"};
      return name == "CMakeLists.txt" ||
             extensions.count(fs::path(name).extension().string());
    }
    // (a real path: in the tree, not hidden)
    bool allowed(const fs::path &real) const
    {
      fs::path rel = real.lexically_relative(_root);
      if(rel.empty()) return false;
      if(rel == ".") return true;
      for(const fs::path &p : rel) {
        std::string s = p.string();
        if(s == ".." || (s.size() && s[0] == '.')) return false;
      }
      return true;
    }
    // a directory searched: not hidden, not a build directory, not a
    // repository of its own, not a link
    static bool searched(const fs::path &d, const std::string &name)
    {
      std::error_code ec;
      fs::path p = d / name;
      return !(name[0] == '.' || name.compare(0, 5, "build") == 0 ||
               name == "__pycache__" || name == "node_modules" ||
               fs::is_symlink(p, ec) || fs::exists(p / ".git", ec));
    }
    // the real path of path, relative to the root (the root if empty)
    fs::path resolve(std::string path) const
    {
      path = path.substr(0, path.find_last_not_of(" \t\r\n") + 1);
      path = path.substr(std::min(path.find_first_not_of(" \t\r\n"), path.size()));
      if(path.find('\0') != std::string::npos) throw refused{"Bad path"};
      if(path.size() && (path[0] == '/' || path[0] == '\\' || path[0] == '~' ||
                         fs::path(path).has_root_name()))
        throw refused{"Paths are relative to the root of the source (e.g. "
                      "src/parser/Gmsh.y)"};
      fs::path p = _root;
      std::string part;
      for(char c : path) {
        if(c != '/' && c != '\\') {
          part += c;
          continue;
        }
        if(part == "..") throw refused{"No \"..\" in paths"};
        if(part.size() && part != ".") p /= part;
        part.clear();
      }
      if(part == "..") throw refused{"No \"..\" in paths"};
      if(part.size() && part != ".") p /= part;
      std::error_code ec;
      fs::path real = fs::weakly_canonical(p, ec);
      if(ec || !allowed(real)) throw refused{"Not in the source: " + path};
      if(!fs::exists(real, ec)) throw refused{"No file or directory " + path};
      return real;
    }
    std::string text(const fs::path &real) const
    {
      std::error_code ec;
      if(fs::file_size(real, ec) > maxFile)
        throw refused{"File too large: " + relative(real)};
      std::ifstream in(real, std::ios::binary);
      std::ostringstream s;
      s << in.rdbuf();
      return s.str();
    }
    void files(const fs::path &top,
               const std::function<bool(const fs::path &)> &f) const
    {
      std::error_code ec;
      if(fs::is_regular_file(top, ec)) {
        if(program(top.filename().string())) f(top);
        return;
      }
      walk(top, f);
    }
    // (false when f stops)
    bool walk(const fs::path &d,
              const std::function<bool(const fs::path &)> &f) const
    {
      static const std::set<std::string> generated = {
        "Gmsh.tab.cpp", "Gmsh.tab.hpp", "Gmsh.yy.cpp"};
      static const std::vector<std::string> first = {"src", "api"};
      std::vector<std::string> dirs, names;
      std::error_code ec;
      for(auto it = fs::directory_iterator(d, ec);
          !ec && it != fs::directory_iterator(); it.increment(ec)) {
        std::string name = it->path().filename().string();
        if(it->is_directory(ec))
          dirs.push_back(name);
        else
          names.push_back(name);
      }
      std::sort(names.begin(), names.end());
      for(auto &name : names) {
        fs::path p = d / name;
        if(!program(name) || name[0] == '.' || generated.count(name)) continue;
        if(fs::is_symlink(p, ec) && !allowed(fs::weakly_canonical(p, ec)))
          continue;
        if(!f(p)) return false;
      }
      // (the directories searched first at the root: Gmsh itself, its API)
      auto rank = [&](const std::string &x) {
        auto i = std::find(first.begin(), first.end(), x);
        return d == _root && i != first.end() ? i - first.begin() :
                                                (long)first.size();
      };
      std::sort(dirs.begin(), dirs.end(), [&](auto &a, auto &b) {
        return std::make_pair(rank(a), a) < std::make_pair(rank(b), b);
      });
      for(auto &name : dirs)
        if(searched(d, name) && !walk(d / name, f)) return false;
      return true;
    }
    value search(const std::string &query, const std::string &path,
                 int max) const
    {
      if(query.empty()) throw refused{"No query"};
      if(query.size() > 200) throw refused{"Query too long"};
      int n = std::min(std::max(max > 0 ? max : 50, 1), maxResults);
      // (case-insensitive if the query has no capitals)
      auto lower = [](std::string s) {
        for(auto &c : s) c = std::tolower((unsigned char)c);
        return s;
      };
      bool fold = query == lower(query);
      picojson::array results;
      bool truncated = false;
      files(resolve(path), [&](const fs::path &real) {
        std::string original;
        try {
          original = text(real);
        } catch(refused &) {
          return true;
        }
        // (the same bytes, folded)
        std::string t = fold ? lower(original) : original;
        if(t.find(query) == std::string::npos) return true;
        std::istringstream in(original);
        std::size_t start = 0;
        int i = 0;
        for(std::string line; std::getline(in, line); i++) {
          std::string l = fold ? t.substr(start, line.size()) : line;
          start += line.size() + 1;
          if(l.find(query) == std::string::npos) continue;
          if((int)results.size() == n) {
            truncated = true;
            return false;
          }
          std::size_t a = line.find_first_not_of(" \t\r\n\f\v");
          std::size_t b = line.find_last_not_of(" \t\r\n\f\v");
          object r;
          r["path"] = value(relative(real));
          r["line"] = number(i + 1);
          r["text"] = value(cut(a == std::string::npos ? "" :
                                  line.substr(a, b - a + 1), maxFound));
          results.push_back(value(r));
        }
        return true;
      });
      object o;
      o["results"] = value(results);
      o["truncated"] = value(truncated);
      return value(o);
    }
    value read(const std::string &path, int start, int end) const
    {
      fs::path real = resolve(path);
      std::error_code ec;
      object o;
      o["path"] = value(relative(real));
      if(fs::is_directory(real, ec)) {
        std::vector<std::string> names;
        for(auto it = fs::directory_iterator(real, ec);
            !ec && it != fs::directory_iterator(); it.increment(ec))
          names.push_back(it->path().filename().string());
        std::sort(names.begin(), names.end());
        picojson::array dirs, files;
        for(auto &x : names) {
          fs::path p = real / x;
          if(fs::is_directory(p, ec)) {
            if(searched(real, x)) dirs.push_back(value(x + "/"));
          }
          else if(program(x) && fs::is_regular_file(p, ec) &&
                  allowed(fs::weakly_canonical(p, ec)))
            files.push_back(value(x));
        }
        dirs.insert(dirs.end(), files.begin(), files.end());
        o["entries"] = value(dirs);
        return value(o);
      }
      if(!program(real.filename().string()))
        throw refused{"Not a file of the source (C++, parser, CMake, Python, "
                      ".geo or documentation): " +
                      path};
      std::vector<std::string> lines;
      std::istringstream in(text(real));
      for(std::string l; std::getline(in, l);) lines.push_back(l);
      int total = lines.size();
      start = std::max(start > 0 ? start : 1, 1);
      if(start > total)
        throw refused{path + " has " + std::to_string(total) + " lines"};
      end = std::min({end > 0 ? end : start + 199, start + maxLines - 1, total});
      std::string content;
      for(int i = start - 1; i < end; i++) {
        char num[16];
        snprintf(num, sizeof(num), "%6d\t", i + 1);
        std::string line = num + cut(lines[i], maxLine);
        if(content.size() && content.size() + line.size() > maxText) {
          end = i;
          break;
        }
        if(content.size()) content += '\n';
        content += line;
      }
      o["start_line"] = number(start);
      o["end_line"] = number(end);
      o["total_lines"] = number(total);
      o["content"] = value(content);
      return value(o);
    }
  };

  // the errors and warnings of Gmsh while a tool runs, given to the model
  // with its result (and still shown where they are shown)
  class collector : public GmshMessage {
  private:
    GmshMessage *_previous;

  public:
    std::vector<std::string> messages;
    collector() : _previous(Msg::GetCallback()) { Msg::SetCallback(this); }
    ~collector() override { Msg::SetCallback(_previous); }
    void operator()(std::string level, std::string message) override
    {
      if(level == "Error" || level == "Warning") {
        const std::string notAdded = " (not added to the script)";
        if(message.size() > notAdded.size() &&
           message.compare(message.size() - notAdded.size(), notAdded.size(),
                           notAdded) == 0)
          message.resize(message.size() - notAdded.size());
        message = level + ": " + message;
        if(std::find(messages.begin(), messages.end(), message) ==
           messages.end())
          messages.push_back(message);
      }
      if(_previous) (*_previous)(level, message);
    }
  };

} // namespace

// the conversation, as the provider has it (the items of its answers given
// back as they are), the calls not yet given their output, the rounds of
// tools since the user's message, the provider, and the source
static picojson::array history;
static std::set<std::string> pending;
static int rounds = 0;
static std::string provider = "openai";
static std::string sourceRoot;
static bool sourceGiven = false, sourceHere = true;

void assistantSetSource(const std::string &root, bool here)
{
  sourceRoot = root;
  sourceHere = here;
  sourceGiven = !here || !root.empty();
}

std::string assistantSource() { return sourceRoot; }

void assistantClear()
{
  history.clear();
  pending.clear();
  rounds = 0;
}

// a call stopped before it ran (the user stopped the conversation): the
// provider wants an output for every call
static void stopPending()
{
  for(auto &id : pending) {
    object o;
    o["type"] = value("function_call_output");
    o["call_id"] = value(id);
    o["output"] = value(std::string("{\"error\":\"Stopped by the user\"}"));
    history.push_back(value(o));
  }
  pending.clear();
}

void assistantAsk(const std::string &text, std::vector<assistantShown> &shown)
{
  stopPending();
  rounds = 0;
  shown.push_back({"user", text, ""});
  object o;
  o["role"] = value("user");
  o["content"] = value(text);
  history.push_back(value(o));
}

std::string assistantRequest(const std::string &name, const std::string &model)
{
  stopPending();
  provider = name;
  std::string guidance = instructions;
  if(sourceGiven) guidance += std::string("\n") + sourceInstructions;
  picojson::array schemas;
  for(auto &t : tools()) {
    if(t.source && !sourceGiven) continue;
    value parameters;
    picojson::parse(parameters, t.parameters);
    object o;
    o["type"] = value("function");
    o["name"] = value(t.name);
    o["description"] = value(t.description);
    o["parameters"] = parameters;
    o["strict"] = value(true);
    schemas.push_back(value(o));
  }
  object r;
  r["model"] = value(model);
  r["instructions"] = value(guidance);
  r["input"] = value(history);
  r["tools"] = value(schemas);
  return json(value(r));
}

std::string assistantError(const std::string &name, int status,
                           const std::string &body)
{
  if(status >= 200 && status < 300) return "";
  const assistantProvider *p = assistantFindProvider(name);
  std::string label = p ? p->label : name;
  value v;
  picojson::parse(v, body);
  std::string why = str(member(member(v, "error"), "message"));
  if(why.empty()) why = "error " + std::to_string(status);
  if(status == 401) return "Key refused by " + label + ": " + why;
  return label + " answered " + std::to_string(status) + ": " + why;
}

std::vector<std::string> assistantModels(const std::string &body)
{
  std::vector<std::string> models;
  value v;
  picojson::parse(v, body);
  if(!member(v, "data").is<picojson::array>()) return models;
  for(auto &m : member(v, "data").get<picojson::array>())
    if(str(member(m, "id")).size()) models.push_back(str(member(m, "id")));
  std::sort(models.begin(), models.end());
  return models;
}

bool assistantAnswer(int status, const std::string &body,
                     std::vector<assistantShown> &shown,
                     std::vector<assistantCall> &calls)
{
  calls.clear();
  std::string error = assistantError(provider, status, body);
  value answer;
  if(error.empty() && (!picojson::parse(answer, body).empty() ||
                       !answer.is<object>()))
    error = "Answer not understood";
  if(error.size()) {
    shown.push_back({"error", error, ""});
    return false;
  }
  picojson::array output;
  if(member(answer, "output").is<picojson::array>())
    output = member(answer, "output").get<picojson::array>();
  for(auto &item : output) {
    history.push_back(item);
    std::string type = str(member(item, "type"));
    if(type == "message" && member(item, "content").is<picojson::array>()) {
      for(auto &c : member(item, "content").get<picojson::array>()) {
        std::string t = str(member(c, "type"));
        if(t == "output_text")
          shown.push_back({"assistant", str(member(c, "text")), ""});
        else if(t == "refusal")
          shown.push_back({"error", str(member(c, "refusal")), ""});
      }
    }
    else if(type == "function_call") {
      assistantCall c;
      c.id = str(member(item, "call_id"));
      c.name = str(member(item, "name"));
      c.arguments = str(member(item, "arguments"));
      for(auto &t : tools()) {
        if(c.name != t.name) continue;
        c.here = !t.source || sourceHere;
        c.modifies = t.modifies;
      }
      calls.push_back(c);
      pending.insert(c.id);
    }
  }
  if(calls.empty()) {
    if(str(member(answer, "status")) == "incomplete") {
      std::string why = str(member(member(answer, "incomplete_details"), "reason"));
      if(why.size()) why = " (" + why + ")";
      shown.push_back({"error", "Answer cut short" + why, ""});
    }
    return false;
  }
  // (a bound for a model that would not stop)
  if(++rounds == 30) {
    shown.push_back({"error", "Stopped after 30 rounds of tools", ""});
    return false;
  }
  return true;
}

// what a tool did, as the conversation shows it (its commands, or its
// arguments given), and its result given to the model
static void told(const assistantCall &call, const value &args,
                 const value &result, std::vector<assistantShown> &shown)
{
  std::string error = str(member(result, "error"));
  bool failed = error.size() || (member(result, "added").is<bool>() &&
                                 !member(result, "added").get<bool>());
  std::string what = call.name;
  std::replace(what.begin(), what.end(), '_', ' ');
  if(failed) what += ": " + (error.size() ? error : std::string("not added"));
  // (the arguments in the order of the parameters of the tool)
  std::string code = str(member(args, "commands"));
  value parameters;
  for(auto &t : tools())
    if(call.name == t.name) picojson::parse(parameters, t.parameters);
  if(code.empty() && member(parameters, "required").is<picojson::array>()) {
    for(auto &k : member(parameters, "required").get<picojson::array>()) {
      const value &a = member(args, str(k));
      if(a.is<picojson::null>() || a.to_str().empty()) continue;
      if(code.size()) code += "\n";
      code += str(k) + ": " + a.to_str();
    }
  }
  shown.push_back({failed ? "tool failed" : "tool", what, code});
  object o;
  o["type"] = value("function_call_output");
  o["call_id"] = value(call.id);
  o["output"] = value(json(result));
  history.push_back(value(o));
  pending.erase(call.id);
}

// the script of the model: its .geo file, if it is one
static std::string scriptFile()
{
  std::string f = GModel::current()->getFileName();
  std::vector<std::string> s = SplitFileName(f);
  std::string ext = s[2];
  for(auto &c : ext) c = std::tolower((unsigned char)c);
  return ext == ".geo" && StatFile(f) == 0 ? f : "";
}

// the model as the assistant sees it (the end of its script if it is long)
static value modelState()
{
  GModel *m = GModel::current();
  object o;
  o["file"] = value(GetFileNameWithoutPath(m->getFileName()));
  std::string script;
  if(scriptFile().size()) {
    std::ifstream in(scriptFile(), std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    script = s.str();
    if(script.size() > 20000) {
      std::size_t i = script.size() - 20000;
      while(i < script.size() && ((unsigned char)script[i] & 0xC0) == 0x80) i++;
      script = "...\n" + script.substr(i);
    }
  }
  o["script"] = value(script);
  object entities;
  entities["points"] = number(m->getNumVertices());
  entities["curves"] = number(m->getNumEdges());
  entities["surfaces"] = number(m->getNumFaces());
  entities["volumes"] = number(m->getNumRegions());
  o["entities"] = value(entities);
  SBoundingBox3d bb = m->bounds();
  if(bb.empty() || !(m->getNumVertices() + m->getNumEdges() +
                     m->getNumFaces() + m->getNumRegions()))
    o["boundingBox"] = value();
  else {
    picojson::array box;
    for(double v : {bb.min().x(), bb.min().y(), bb.min().z(), bb.max().x(),
                    bb.max().y(), bb.max().z()}) {
      char b[32];
      snprintf(b, sizeof(b), "%.6g", v);
      box.push_back(number(strtod(b, nullptr)));
    }
    o["boundingBox"] = value(box);
  }
  picojson::array physicals;
  std::map<int, std::vector<GEntity *>> groups[4];
  m->getPhysicalGroups(groups);
  for(int dim = 0; dim < 4; dim++) {
    for(auto &g : groups[dim]) {
      object p;
      p["dim"] = number(dim);
      p["tag"] = number(g.first);
      p["name"] = value(m->getPhysicalName(dim, g.first));
      physicals.push_back(value(p));
    }
  }
  o["physicalGroups"] = value(physicals);
  object mesh;
  for(auto &n : std::vector<std::pair<const char *, const char *>>{
        {"nodes", "NbNodes"},
        {"triangles", "NbTriangles"},
        {"quadrangles", "NbQuadrangles"},
        {"tetrahedra", "NbTetrahedra"},
        {"hexahedra", "NbHexahedra"}}) {
    double v = 0;
    GmshGetOption("Mesh", n.second, v);
    mesh[n.first] = number(v);
  }
  o["mesh"] = value(mesh);
  picojson::array kernels = {value("Built-in")};
#if defined(HAVE_OCC)
  kernels.push_back(value("OpenCASCADE"));
#endif
#if defined(HAVE_DISCRETECAD)
  kernels.push_back(value("Discrete"));
#endif
  o["kernels"] = value(kernels);
  return value(o);
}

static value failure(const std::string &why)
{
  object o;
  o["error"] = value(why);
  return value(o);
}

// what a tool does (args: its arguments), and what it changed
static value runTool(const std::string &name, const value &args, int &changes)
{
  auto integer = [&](const char *k) {
    return member(args, k).is<double>() ? (int)member(args, k).get<double>() : 0;
  };
  auto string = [&](const char *k) { return str(member(args, k)); };
  if(name == "get_model_state") return modelState();
  if(name == "search_source" || name == "read_source") {
    if(!sourceGiven || !sourceHere) return failure("No source given");
    sourceTree tree(sourceRoot);
    try {
      return name == "search_source" ?
               tree.search(string("query"), string("path"),
                           integer("max_results")) :
               tree.read(string("path"), integer("start_line"),
                         integer("end_line"));
    } catch(refused &r) {
      return failure(r.why);
    }
  }
  int entities = CTX::instance()->entitiesStamp;
  object o;
  if(name == "add_geo") {
    std::string commands = string("commands");
    if(commands.find_first_not_of(" \t\r\n") == std::string::npos) {
      o["added"] = value(false);
      o["error"] = value("No commands");
      return value(o);
    }
    if(std::regex_search(commands, std::regex("\\b(SystemCall|Exit)\\b"))) {
      o["added"] = value(false);
      o["error"] = value("SystemCall and Exit are not for the assistant");
      return value(o);
    }
    bool added = scriptAddGeo(commands, GModel::current()->getFileName());
    GModel::current()->setSelection(0);
    SetBoundingBox();
    o["added"] = value(added);
  }
  else if(name == "undo_last") {
    if(scriptFile().empty()) return failure("The model has no script");
    changes |= RunItem(*FindItem("script_remove_last"));
    o["done"] = value(true);
  }
  else if(name == "mesh") {
    const actionItem *item =
      FindItem("mesh_" + std::to_string(integer("dimension")) + "d");
    if(!item)
      return failure("No mesh of dimension " +
                     std::to_string(integer("dimension")));
    changes |= RunItem(*item);
    o["mesh"] = member(modelState(), "mesh");
  }
  else
    return failure("No tool " + name);
  if(CTX::instance()->entitiesStamp != entities)
    changes |= ActionModelChanged;
  return value(o);
}

void assistantRun(assistantCall &call, std::vector<assistantShown> &shown,
                  const std::string &refused)
{
  value args;
  if(!picojson::parse(args, call.arguments).empty() || !args.is<object>())
    args = value(object());
  value result;
  if(refused.size())
    result = failure(refused);
  else {
    Msg::NoThrow noThrow;
    collector c;
    try {
      result = runTool(call.name, args, call.changes);
    } catch(...) {
      result = failure(Msg::GetLastError());
    }
    if(c.messages.size() && result.is<object>()) {
      picojson::array m;
      for(auto &s : c.messages) m.push_back(value(s));
      result.get<object>()["messages"] = value(m);
    }
  }
  told(call, args, result, shown);
}

void assistantOutput(const assistantCall &call, const std::string &result,
                     std::vector<assistantShown> &shown)
{
  value args, r;
  if(!picojson::parse(args, call.arguments).empty() || !args.is<object>())
    args = value(object());
  if(!picojson::parse(r, result).empty() || !r.is<object>())
    r = failure("Not understood: " + cut(result, 200));
  told(call, args, r, shown);
}
