#ifndef MOVIELOADER_H
#define MOVIELOADER_H

#include "inventory.h"
#include <string>

using namespace std;

class MovieLoader {
public:
  static void loadMovies(const string &filename, Inventory &inventory);
};

#endif