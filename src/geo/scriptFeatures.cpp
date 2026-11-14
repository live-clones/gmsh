// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <algorithm>
#include <cctype>
#include <sstream>
#include "scriptFeatures.h"
#include "scriptStringInterface.h"

namespace {
  const char *suppressMark = "//~ ";

  std::string trim(const std::string &s)
  {
    const std::size_t a = s.find_first_not_of(" \t\r\n");
    if(a == std::string::npos) return "";
    const std::size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
  }

  // the text without the marks of suppressed lines at the start of its lines
  std::string unsuppressed(const std::string &text)
  {
    std::string out;
    const std::string mark = suppressMark;
    std::size_t i = 0;
    while(i < text.size()) {
      std::size_t j = i;
      while(j < text.size() && (text[j] == ' ' || text[j] == '\t')) j++;
      if(text.compare(j, mark.size(), mark) == 0) {
        out += text.substr(i, j - i);
        i = j + mark.size();
      }
      const std::size_t e = text.find('\n', i);
      const std::size_t n = e == std::string::npos ? text.size() : e + 1;
      out += text.substr(i, n - i);
      i = n;
    }
    return out;
  }

  // the parts of a list separated by sep outside of brackets, quotes and
  // comments
  std::vector<std::string> split(const std::string &s, char sep)
  {
    std::vector<std::string> parts;
    int depth = 0;
    bool quoted = false;
    std::string current;
    for(std::size_t i = 0; i < s.size(); i++) {
      const char c = s[i];
      if(quoted) {
        if(c == '\\' && i + 1 < s.size()) {
          current += c;
          current += s[++i];
          continue;
        }
        if(c == '"') quoted = false;
      }
      else if(c == '"')
        quoted = true;
      else if(c == '(' || c == '{' || c == '[')
        depth++;
      else if(c == ')' || c == '}' || c == ']')
        depth--;
      else if(c == sep && !depth) {
        parts.push_back(trim(current));
        current.clear();
        continue;
      }
      current += c;
    }
    if(!trim(current).empty() || !parts.empty()) parts.push_back(trim(current));
    return parts;
  }

  // the text between the brackets opening at i (s[i] is the opening one), and
  // the position after the closing one; false if it is not closed
  bool bracketed(const std::string &s, std::size_t i, std::string &inside,
                 std::size_t &after)
  {
    const char open = s[i], close = open == '{' ? '}' : open == '(' ? ')' : ']';
    int depth = 0;
    bool quoted = false;
    for(std::size_t j = i; j < s.size(); j++) {
      const char c = s[j];
      if(quoted) {
        if(c == '\\') j++;
        else if(c == '"') quoted = false;
        continue;
      }
      if(c == '"') quoted = true;
      else if(c == open) depth++;
      else if(c == close && !--depth) {
        inside = s.substr(i + 1, j - i - 1);
        after = j + 1;
        return true;
      }
    }
    return false;
  }

  std::size_t skipSpaces(const std::string &s, std::size_t i)
  {
    while(i < s.size() && std::isspace((unsigned char)s[i])) i++;
    return i;
  }

  // the shapes the modelers read (solids and surfaces of the factories), by
  // the name of their command
  const scriptShape *shapeOf(const std::string &command)
  {
    static const char *names[] = {"Box",  "Sphere",    "Cylinder", "Cone",
                                  "Torus", "Wedge", "Rectangle", "Disk"};
    bool known = false;
    for(const char *n : names) known = known || command == n;
    if(!known) return nullptr;
    for(auto &s : scriptShapes())
      if(s.label == command) return &s;
    return nullptr;
  }

  const char *booleanLabel(const std::string &command)
  {
    if(command == "BooleanUnion") return "Union";
    if(command == "BooleanIntersection") return "Intersection";
    if(command == "BooleanDifference") return "Difference";
    if(command == "BooleanFragments") return "Fragments";
    return nullptr;
  }

  // the entities of a list of the operands of a boolean ("Volume{1}; Delete;"),
  // and whether they are deleted
  void operands(const std::string &s, std::string &entities, bool &deleted)
  {
    entities.clear();
    deleted = false;
    for(auto &p : split(s, ';')) {
      if(p.empty()) continue;
      if(p == "Delete") {
        deleted = true;
        continue;
      }
      if(!entities.empty()) entities += "; ";
      entities += p;
    }
  }

  // the feature a statement (without the marks of suppressed lines) makes
  void read(const std::string &statement, scriptFeature &f)
  {
    f.kind = "text";
    f.label = trim(statement);
    if(f.label.size() > 60) f.label = f.label.substr(0, 57) + "...";
    std::string s = trim(statement);
    if(s.empty()) return;
    if(s.back() == ';') s = trim(s.substr(0, s.size() - 1));
    else if(s.back() != '}' && s.back() != ')') return;
    // (an assignment of what the command gives)
    std::string assigned, command;
    std::size_t i = 0;
    while(i < s.size() && (std::isalnum((unsigned char)s[i]) || s[i] == '_'))
      i++;
    command = s.substr(0, i);
    std::size_t j = skipSpaces(s, i);
    if(j + 1 < s.size() && s[j] == '(' && s[j + 1] == ')') {
      const std::size_t k = skipSpaces(s, j + 2);
      if(k < s.size() && s[k] == '=' && (k + 1 >= s.size() || s[k + 1] != '=')) {
        assigned = command + "()";
        s = trim(s.substr(k + 1));
        i = 0;
        while(i < s.size() && (std::isalnum((unsigned char)s[i]) || s[i] == '_'))
          i++;
        command = s.substr(0, i);
        j = skipSpaces(s, i);
      }
    }
    if(command == "SetFactory" && j < s.size() && s[j] == '(') {
      std::string inside;
      std::size_t after;
      if(!bracketed(s, j, inside, after)) return;
      f.kind = "factory";
      f.name = command;
      f.fields = {{"Factory", trim(inside)}};
      std::string factory = trim(inside);
      if(factory.size() > 1 && factory.front() == '"') factory = factory.substr(1);
      if(!factory.empty() && factory.back() == '"') factory.pop_back();
      f.label = "Factory " + factory;
      return;
    }
    if(const scriptShape *shape = shapeOf(command)) {
      // Name(tag) = {values};
      std::string tag, values;
      std::size_t after;
      if(j >= s.size() || s[j] != '(' || !bracketed(s, j, tag, after)) return;
      std::size_t k = skipSpaces(s, after);
      if(k >= s.size() || s[k] != '=') return;
      k = skipSpaces(s, k + 1);
      if(k >= s.size() || s[k] != '{' || !bracketed(s, k, values, after)) return;
      if(skipSpaces(s, after) != s.size()) return;
      f.kind = "shape";
      f.name = shape->name;
      f.assigned = assigned;
      f.tag = trim(tag);
      f.label = shape->label + " " + f.tag;
      const std::vector<std::string> v = split(values, ',');
      for(std::size_t m = 0; m < v.size(); m++)
        f.fields.push_back(
          {m < shape->fields.size() ? shape->fields[m].first :
                                      "Value " + std::to_string(m + 1),
           v[m]});
      return;
    }
    if(const char *label = booleanLabel(command)) {
      // Boolean...{ object }{ tool }
      std::string object, tool;
      std::size_t after;
      if(j >= s.size() || s[j] != '{' || !bracketed(s, j, object, after)) return;
      const std::size_t k = skipSpaces(s, after);
      if(k >= s.size() || s[k] != '{' || !bracketed(s, k, tool, after)) return;
      if(skipSpaces(s, after) != s.size()) return;
      std::string oe, te;
      bool od, td;
      operands(object, oe, od);
      operands(tool, te, td);
      f.kind = "boolean";
      f.name = command;
      f.assigned = assigned;
      f.label = label;
      f.fields = {{"Object", oe},
                  {"Delete object", od ? "1" : "0"},
                  {"Tool", te},
                  {"Delete tool", td ? "1" : "0"}};
      return;
    }
    if(command == "ShapeFromFile" && j < s.size() && s[j] == '(') {
      // ShapeFromFile("file"[, angle[, curveAngle[, tolerance]]]): the
      // triangulations of the file as read, or with their topology
      std::string inside;
      std::size_t after;
      if(!bracketed(s, j, inside, after) || skipSpaces(s, after) != s.size())
        return;
      const std::vector<std::string> v = split(inside, ',');
      if(v.empty() || v.size() > 4) return;
      static const char *names[4] = {"File", "Angle", "Curve angle",
                                     "Tolerance"};
      f.kind = "import";
      f.name = command;
      f.assigned = assigned;
      std::string file = v[0];
      if(file.size() > 1 && file.front() == '"' && file.back() == '"')
        file = file.substr(1, file.size() - 2);
      f.label = (v.size() == 1 ? "Load " : "Import ") +
                file.substr(file.find_last_of("/\\") + 1);
      for(std::size_t m = 0; m < 4 && (m < v.size() || v.size() > 1); m++)
        f.fields.push_back({names[m], m < v.size() ? v[m] : ""});
      return;
    }
    if(command == "HealShapes") {
      // HealShapes{ surfaces }[{ tolerance }] (all the triangulations as read
      // if empty; the tolerance proposed if none)
      std::string list, tolerance;
      std::size_t after;
      if(j >= s.size() || s[j] != '{' || !bracketed(s, j, list, after)) return;
      std::size_t k = skipSpaces(s, after);
      if(k < s.size() && s[k] == '{') {
        if(!bracketed(s, k, tolerance, after)) return;
        k = skipSpaces(s, after);
      }
      if(k != s.size()) return;
      f.kind = "heal";
      f.name = command;
      f.label = "Heal";
      f.fields = {{"Surfaces", trim(list)}, {"Tolerance", trim(tolerance)}};
      return;
    }
    if(command == "ClassifySurfaces") {
      // ClassifySurfaces{ surfaces }{ angle[, curveAngle] } (all the
      // triangulations as read if empty)
      std::string list, values;
      std::size_t after;
      if(j >= s.size() || s[j] != '{' || !bracketed(s, j, list, after)) return;
      const std::size_t k = skipSpaces(s, after);
      if(k >= s.size() || s[k] != '{' || !bracketed(s, k, values, after) ||
         skipSpaces(s, after) != s.size())
        return;
      const std::vector<std::string> v = split(values, ',');
      if(v.empty() || v.size() > 2) return;
      f.kind = "classify";
      f.name = command;
      f.assigned = assigned;
      f.label = "Classify";
      f.fields = {{"Surfaces", trim(list)},
                  {"Angle", v[0]},
                  {"Curve angle", v.size() > 1 ? v[1] : ""}};
      return;
    }
    if(command == "RecognizeShapes") {
      // RecognizeShapes{ shapes }[{ tolerance }] (all the classified surfaces
      // if empty; Geometry.DiscreteTolerance times their size if no
      // tolerance)
      std::string list, tolerance;
      std::size_t after;
      if(j >= s.size() || s[j] != '{' || !bracketed(s, j, list, after)) return;
      std::size_t k = skipSpaces(s, after);
      if(k < s.size() && s[k] == '{') {
        if(!bracketed(s, k, tolerance, after)) return;
        k = skipSpaces(s, after);
      }
      if(k != s.size()) return;
      f.kind = "recognize";
      f.name = command;
      f.label = "Recognize";
      f.fields = {{"Shapes", trim(list)}, {"Tolerance", trim(tolerance)}};
      return;
    }
    if(command == "Fillet") {
      // Fillet{volumes}{curves}{radii}
      std::string list[3];
      std::size_t k = j;
      for(int m = 0; m < 3; m++) {
        std::size_t after;
        if(k >= s.size() || s[k] != '{' || !bracketed(s, k, list[m], after))
          return;
        k = skipSpaces(s, after);
      }
      if(k != s.size()) return;
      f.kind = "fillet";
      f.name = command;
      f.assigned = assigned;
      f.label = "Fillet";
      f.fields = {{"Volumes", trim(list[0])},
                  {"Curves", trim(list[1])},
                  {"Radius", trim(list[2])}};
      return;
    }
  }

  // the field of a feature, or null
  std::string *field(scriptFeature &f, const std::string &name)
  {
    for(auto &p : f.fields)
      if(p.first == name) return &p.second;
    return nullptr;
  }

  // the line of the script holding position i: from its start to after its
  // end
  void lineAround(const std::string &script, std::size_t i, std::size_t &a,
                  std::size_t &b)
  {
    a = script.rfind('\n', i ? i - 1 : 0);
    a = (a == std::string::npos || i == 0) ? 0 : a + 1;
    b = script.find('\n', i);
    b = b == std::string::npos ? script.size() : b + 1;
  }
} // namespace

std::vector<scriptFeature> scriptFeatures(const std::string &script)
{
  std::vector<scriptFeature> features;
  const std::string mark = suppressMark;
  std::size_t i = 0;
  const std::size_t n = script.size();
  // (the statements: ended by a semicolon outside of brackets, or by the end
  // of their line for those of the control flow; the comments skipped, but
  // not the lines of suppressed statements)
  while(i < n) {
    // the start of the next statement
    while(i < n) {
      if(std::isspace((unsigned char)script[i])) {
        i++;
        continue;
      }
      if(script.compare(i, mark.size(), mark) == 0) break;
      if(script.compare(i, 2, "//") == 0) {
        const std::size_t e = script.find('\n', i);
        i = e == std::string::npos ? n : e + 1;
        continue;
      }
      if(script.compare(i, 2, "/*") == 0) {
        const std::size_t e = script.find("*/", i + 2);
        i = e == std::string::npos ? n : e + 2;
        continue;
      }
      break;
    }
    if(i >= n) break;
    const std::size_t begin = i;
    const bool suppressed = script.compare(i, mark.size(), mark) == 0;
    // (a statement of the control flow: to the end of its line)
    std::size_t w = suppressed ? i + mark.size() : i;
    std::size_t we = w;
    while(we < n && std::isalpha((unsigned char)script[we])) we++;
    const std::string word = script.substr(w, we - w);
    static const char *lineStatements[] = {"For",   "EndFor", "If",
                                           "ElseIf", "Else", "EndIf",
                                           "Macro", "Function", "Return"};
    bool lineOnly = false;
    for(const char *l : lineStatements) lineOnly = lineOnly || word == l;
    // (the commands whose arguments are groups in braces, or in parentheses,
    // written without semicolon by the interfaces: ended by their last group)
    std::size_t groups = 0;
    bool parenthesized = false;
    std::size_t commandStart = w;
    {
      std::size_t c = w;
      while(c < n && (std::isalnum((unsigned char)script[c]) || script[c] == '_')) c++;
      std::size_t d = c;
      while(d < n && (script[d] == ' ' || script[d] == '\t')) d++;
      std::string command = script.substr(w, c - w);
      if(script.compare(d, 2, "()") == 0) {
        // (an assignment: the command after the equal sign)
        d += 2;
        while(d < n && (script[d] == ' ' || script[d] == '\t')) d++;
        if(d < n && script[d] == '=') {
          d++;
          while(d < n && (script[d] == ' ' || script[d] == '\t')) d++;
          std::size_t e = d;
          while(e < n && (std::isalnum((unsigned char)script[e]) || script[e] == '_'))
            e++;
          command = script.substr(d, e - d);
          commandStart = d;
        }
      }
      if(booleanLabel(command) || command == "ClassifySurfaces")
        groups = 2;
      else if(command == "HealShapes" || command == "RecognizeShapes")
        groups = 2;
      else if(command == "ShapeFromFile")
        parenthesized = true;
      else if(command == "Fillet") groups = 3;
      else if(command == "Chamfer") groups = 4;
    }
    std::size_t end = n;
    if(lineOnly) {
      const std::size_t e = script.find('\n', i);
      end = e == std::string::npos ? n : e;
    }
    else {
      int depth = 0;
      bool quoted = false;
      std::size_t closed = 0;
      for(std::size_t j = i; j < n; j++) {
        const char c = script[j];
        if(quoted) {
          if(c == '\\') j++;
          else if(c == '"') quoted = false;
          continue;
        }
        if(c == '"') quoted = true;
        else if(script.compare(j, 2, "//") == 0 &&
                script.compare(j, mark.size(), mark) != 0) {
          // (a comment to the end of the line; a suppressed statement goes on
          // after the mark of its next line)
          const std::size_t e = script.find('\n', j);
          if(e == std::string::npos) break;
          j = e;
        }
        else if(script.compare(j, mark.size(), mark) == 0)
          j += mark.size() - 1;
        else if(c == '(' || c == '{' || c == '[')
          depth++;
        else if(c == ')' || c == '}' || c == ']') {
          depth--;
          // (or by a group after which no other one follows: the last ones
          // can be optional)
          std::size_t following = j + 1;
          while(following < n &&
                (script[following] == ' ' || script[following] == '\t'))
            following++;
          if((c == '}' && !depth && groups &&
              (++closed == groups ||
               (following < n && script[following] == ';'))) ||
             (c == ')' && !depth && parenthesized && j > commandStart)) {
            // (its semicolon, if it has one)
            std::size_t k = j + 1;
            while(k < n && (script[k] == ' ' || script[k] == '\t')) k++;
            end = k < n && script[k] == ';' ? k + 1 : j + 1;
            break;
          }
        }
        else if(c == ';' && depth <= 0) {
          end = j + 1;
          break;
        }
      }
    }
    scriptFeature f;
    f.begin = begin;
    f.end = end;
    f.suppressed = suppressed;
    read(unsuppressed(script.substr(begin, end - begin)), f);
    features.push_back(f);
    i = end;
  }
  return features;
}

std::string scriptFeatureText(const scriptFeature &feature)
{
  std::ostringstream s;
  if(!feature.assigned.empty()) s << feature.assigned << " = ";
  if(feature.kind == "shape") {
    const scriptShape *shape = nullptr;
    for(auto &t : scriptShapes())
      if(t.name == feature.name) shape = &t;
    s << (shape ? shape->label : feature.name) << "(" << feature.tag
      << ") = {";
    // (the optional values at the end left out when empty)
    std::size_t last = feature.fields.size();
    while(last > 0 && trim(feature.fields[last - 1].second).empty()) last--;
    for(std::size_t i = 0; i < last; i++)
      s << (i ? ", " : "") << trim(feature.fields[i].second);
    s << "};";
  }
  else if(feature.kind == "boolean") {
    auto value = [&](const std::string &name) {
      for(auto &p : feature.fields)
        if(p.first == name) return trim(p.second);
      return std::string();
    };
    s << feature.name << "{ " << value("Object") << "; "
      << (value("Delete object") == "1" ? "Delete; " : "") << "}{ "
      << value("Tool") << "; "
      << (value("Delete tool") == "1" ? "Delete; " : "") << "};";
  }
  else if(feature.kind == "fillet") {
    s << "Fillet{" << trim(feature.fields[0].second) << "}{"
      << trim(feature.fields[1].second) << "}{"
      << trim(feature.fields[2].second) << "};";
  }
  else if(feature.kind == "import" || feature.kind == "classify") {
    // (the optional values at the end left out when empty, those before a
    // value given written with their defaults)
    std::size_t last = feature.fields.size();
    while(last > 1 && trim(feature.fields[last - 1].second).empty()) last--;
    auto value = [&](std::size_t i) {
      const std::string v = trim(feature.fields[i].second);
      if(!v.empty()) return v;
      const std::string &name = feature.fields[i].first;
      return std::string(name == "Angle"         ? "40 * Pi / 180" :
                         name == "Curve angle"   ? "Pi" :
                                                   "-1");
    };
    if(feature.kind == "import") {
      std::string file = trim(feature.fields[0].second);
      if(file.empty() || file.front() != '"') file = "\"" + file + "\"";
      s << "ShapeFromFile(" << file;
      for(std::size_t i = 1; i < last; i++) s << ", " << value(i);
      s << ");";
    }
    else {
      const std::string list = trim(feature.fields[0].second);
      s << feature.name << "{ " << list << (list.empty() ? "" : " ")
        << "}{ ";
      for(std::size_t i = 1; i < std::max<std::size_t>(last, 2); i++)
        s << (i > 1 ? ", " : "") << value(i);
      s << " };";
    }
  }
  else if(feature.kind == "heal" || feature.kind == "recognize") {
    const std::string list = trim(feature.fields[0].second);
    s << feature.name << "{ " << list << (list.empty() ? "" : " ") << "}";
    if(feature.fields.size() > 1 && !trim(feature.fields[1].second).empty())
      s << "{ " << trim(feature.fields[1].second) << " }";
    s << ";";
  }
  else if(feature.kind == "factory") {
    std::string factory = trim(feature.fields[0].second);
    if(factory.empty() || factory.front() != '"')
      factory = "\"" + factory + "\"";
    s << "SetFactory(" << factory << ");";
  }
  else
    return "";
  return s.str();
}

std::string scriptSetFeatureField(const std::string &script, int index,
                                  const std::string &name,
                                  const std::string &value)
{
  std::vector<scriptFeature> features = scriptFeatures(script);
  if(index < 0 || index >= (int)features.size()) return script;
  scriptFeature &f = features[index];
  std::string *v = field(f, name);
  if(!v) return script;
  *v = value;
  std::string text = scriptFeatureText(f);
  if(text.empty()) return script;
  if(f.suppressed) text = suppressMark + text;
  return script.substr(0, f.begin) + text + script.substr(f.end);
}

std::string scriptSuppressFeature(const std::string &script, int index,
                                  bool suppress)
{
  std::vector<scriptFeature> features = scriptFeatures(script);
  if(index < 0 || index >= (int)features.size()) return script;
  const scriptFeature &f = features[index];
  if(f.suppressed == suppress) return script;
  // (the lines of the statement)
  std::size_t a, b, c, d;
  lineAround(script, f.begin, a, b);
  lineAround(script, f.end ? f.end - 1 : 0, c, d);
  const std::string lines = script.substr(a, d - a);
  std::string out;
  if(suppress) {
    std::size_t i = 0;
    while(i < lines.size()) {
      const std::size_t e = lines.find('\n', i);
      const std::size_t next = e == std::string::npos ? lines.size() : e + 1;
      out += suppressMark + lines.substr(i, next - i);
      i = next;
    }
  }
  else
    out = unsuppressed(lines);
  return script.substr(0, a) + out + script.substr(d);
}

std::string scriptRemoveFeature(const std::string &script, int index)
{
  std::vector<scriptFeature> features = scriptFeatures(script);
  if(index < 0 || index >= (int)features.size()) return script;
  const scriptFeature &f = features[index];
  std::size_t begin = f.begin, end = f.end;
  // (with the rest of its line if nothing else is on it, and the "//+" the
  // interfaces write before what they add)
  std::size_t a, b;
  lineAround(script, end ? end - 1 : 0, a, b);
  if(trim(script.substr(end, b - end)).empty()) end = b;
  lineAround(script, begin, a, b);
  if(trim(script.substr(a, begin - a)).empty()) {
    begin = a;
    if(a > 0) {
      std::size_t pa, pb;
      lineAround(script, a - 1, pa, pb);
      if(trim(script.substr(pa, pb - pa)) == "//+") begin = pa;
    }
  }
  return script.substr(0, begin) + script.substr(end);
}
