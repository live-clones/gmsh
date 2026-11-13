// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef SCRIPT_FEATURES_H
#define SCRIPT_FEATURES_H

#include <string>
#include <utility>
#include <vector>

// The history of a model, as the modelers of the two interfaces show it (the
// desktop and the web page): the statements of its script, read as features,
// those that make solids and surfaces (the shapes of scriptShapes()), the
// boolean operations, the fillets and the factories with their fields, the
// others as they are written. The script stays what the model is: a change of
// a feature (a field, suppressed or not, removed) gives the script written
// again, which the interface reads again.
//
// A suppressed feature has its lines commented out with "//~ ", which the
// modelers read back as the feature, suppressed.
struct scriptFeature {
  // "shape" (name: that of the shape, "add_box"...), "boolean" (name:
  // "BooleanUnion"...), "fillet", the steps of the import of triangulations
  // ("import", "heal", "classify", "recognize"), "factory" or "text"
  std::string kind, name;
  // what the modelers show: "Box 3", "Union", "Fillet", the text of the
  // others
  std::string label;
  // the statement, in the script from begin to end (its semicolon included)
  std::size_t begin, end;
  bool suppressed;
  // the left side of an assignment ("v()" in "v() = BooleanUnion{...};"), the
  // tag of a shape
  std::string assigned, tag;
  // its fields: their names and their values, expressions as written
  std::vector<std::pair<std::string, std::string> > fields;
};

// The features of a script
std::vector<scriptFeature> scriptFeatures(const std::string &script);

// The statement of a feature, written from its fields
std::string scriptFeatureText(const scriptFeature &feature);

// The script with the field of the feature at index set to value, the
// feature suppressed or not, or without it; the script as it was if index is
// not that of a feature (or if the field is not one of it)
std::string scriptSetFeatureField(const std::string &script, int index,
                                  const std::string &field,
                                  const std::string &value);
std::string scriptSuppressFeature(const std::string &script, int index,
                                  bool suppress);
std::string scriptRemoveFeature(const std::string &script, int index);

#endif
