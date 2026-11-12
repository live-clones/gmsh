// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef ASSISTANT_H
#define ASSISTANT_H

#include <string>
#include <vector>

// The assistant of the graphical interfaces (the desktop, the web page): a
// model of a provider (OpenAI for now) working for the user on the current
// model, through tools: its state, commands of the .geo language added to its
// script, the last one taken back, its mesh, and the source of Gmsh, read
// only. Gmsh keeps the conversation, makes the requests and runs the tools;
// the interface sends the requests to the provider, with the user's key,
// which Gmsh never gets, and gives back the answers:
//
//   assistantAsk(text, shown);
//   do {
//     body = (POST assistantRequest(provider, model) to its responses);
//     more = assistantAnswer(status, body, shown, calls);
//     for(call : calls)
//       call.here ? assistantRun(call, shown) :
//                   assistantOutput(call, (what the interface ran), shown);
//     (the model shown again if a call changed it)
//   } while(more);

// a provider of models: its name, as the interface shows it, and the URLs
// of its models and of its answers
struct assistantProvider {
  std::string name, label, models, responses;
};
const std::vector<assistantProvider> &assistantProviders();
const assistantProvider *assistantFindProvider(const std::string &name);

// a message of the conversation as the interface shows it, as text (never
// read as HTML): kind is "user", "assistant", "tool", "tool failed", "note" or
// "error"; code the commands or the arguments of a tool
struct assistantShown {
  std::string kind, text, code;
};

// a tool called by the model: run by Gmsh (here) or by the interface (the
// source of Gmsh in the web page, which serve.py gives it); whether it may
// change the model (the interface may refuse it, or prepare the model), and
// what it changed once run (see actionResult in Actions.h)
struct assistantCall {
  std::string id, name, arguments;
  bool here = true, modifies = false;
  int changes = 0;
};

// The source of Gmsh given to the tools search_source and read_source: read
// by Gmsh from the tree at root, or by the interface (root "" and here
// false); none if root is "" and here is true
void assistantSetSource(const std::string &root, bool here = true);
std::string assistantSource();

// A new conversation
void assistantClear();

// A message of the user
void assistantAsk(const std::string &text, std::vector<assistantShown> &shown);

// The body of the next request to the provider (JSON), for one of its models
std::string assistantRequest(const std::string &provider,
                             const std::string &model);

// The answer of the provider to the last request: its HTTP status and its
// body, what to show (the error if it failed), and the calls of tools to run
// (in order, before the next request); false when no request follows
bool assistantAnswer(int status, const std::string &body,
                     std::vector<assistantShown> &shown,
                     std::vector<assistantCall> &calls);

// Run a call here, unless refused is the reason not to (the interface is
// busy); call.changes says what it changed
void assistantRun(assistantCall &call, std::vector<assistantShown> &shown,
                  const std::string &refused = "");

// The result (a JSON object) of a call run by the interface
void assistantOutput(const assistantCall &call, const std::string &result,
                     std::vector<assistantShown> &shown);

// The error of an answer of the provider (its message if it gives one), "" if
// it succeeded
std::string assistantError(const std::string &provider, int status,
                           const std::string &body);

// The models in the list of a provider (the body of its answer), sorted
std::vector<std::string> assistantModels(const std::string &body);

#endif
