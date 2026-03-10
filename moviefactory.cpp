#include "moviefactory.h"
#include <iostream>
#include <sstream>

using namespace std;

MovieFactory &MovieFactory::instance() {
  static MovieFactory factory;
  return factory;
}

void MovieFactory::registerMovie(char code, Creator creator) {
  registry[code] = creator;
}

bool MovieFactory::isRegistered(char code) const {
  return registry.find(code) != registry.end();
}

shared_ptr<Movie> MovieFactory::createMovie(const string &line) {
  if (line.empty()) {
    return nullptr;
  }

  char genreCode = line[0];

  auto it = registry.find(genreCode);
  if (it == registry.end()) {
    cerr << "Unknown movie type: " << genreCode
         << ", discarding line: " << line.substr(2) << "\n";
    return nullptr;
  }

  return it->second(line);
}