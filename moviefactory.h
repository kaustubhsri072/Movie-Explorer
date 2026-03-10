#ifndef MOVIEFACTORY_H
#define MOVIEFACTORY_H

#include "movie.h"
#include <functional>
#include <map>
#include <memory>
#include <string>

using namespace std;

class MovieFactory {
public:
  using Creator = function<shared_ptr<Movie>(const string &)>;

  static MovieFactory &instance();
  void registerMovie(char code, Creator creator);
  shared_ptr<Movie> createMovie(const string &line);
  bool isRegistered(char code) const;

private:
  MovieFactory() = default;
  map<char, Creator> registry;
};

#endif