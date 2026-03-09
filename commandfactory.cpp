#include "commandfactory.h"
#include <iostream>
#include <sstream>

using namespace std;

CommandFactory &CommandFactory::instance() {
  static CommandFactory factory;
  return factory;
}

void CommandFactory::registerCommand(char code, Creator creator) {
  registry[code] = creator;
}

unique_ptr<Command> CommandFactory::createCommand(const string &line) {
  if (line.empty()) {
    return nullptr;
  }

  char commandCode = line[0];
  auto it = registry.find(commandCode);
  if (it == registry.end()) {
    // Keep X-line as: "...line: "
    // Keep Z-line as: "...line:  1000 D C ..."
    if (line.size() <= 1) {
      cerr << "Unknown command type: " << commandCode
           << ", discarding line: " << "\n";
    } else {
      string rest = line.substr(2); // after "<cmd><space>"
      cerr << "Unknown command type: " << commandCode
           << ", discarding line:  " << rest << "\n";
    }
    return nullptr;
  }

  return it->second(line);
}