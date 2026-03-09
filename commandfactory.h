#ifndef COMMANDFACTORY_H
#define COMMANDFACTORY_H

#include "command.h"
#include <functional>
#include <map>
#include <memory>
#include <string>

using namespace std;

class CommandFactory {
public:
  using Creator = function<unique_ptr<Command>(const string &)>;

  static CommandFactory &instance();

  void registerCommand(char code, Creator creator);
  unique_ptr<Command> createCommand(const string &line);

private:
  CommandFactory() = default;
  map<char, Creator> registry;
};

#endif