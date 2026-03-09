#include "movieloader.h"
#include "moviefactory.h"
#include <fstream>
#include <iostream>

using namespace std;

void MovieLoader::loadMovies(const string &filename, Inventory &inventory) {
  ifstream file(filename);
  if (!file) {
    cerr << "ERROR: Cannot open " << filename << "\n";
    return;
  }

  string line;
  while (getline(file, line)) {
    if (line.empty()) {
      continue;
    }

    auto movie = MovieFactory::instance().createMovie(line);
    if (movie) {
      inventory.addMovie(movie);
    }
  }
}