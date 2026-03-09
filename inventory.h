#ifndef INVENTORY_H
#define INVENTORY_H

#include "hashtable.h"
#include "movie.h"
#include <map>
#include <memory>
#include <ostream>
#include <vector>

using namespace std;

class Inventory {
private:
  HashTable<Movie> movieMap;
  map<char, vector<shared_ptr<Movie>>> moviesByGenre;

  static string fullKey(char genre, const string &key);

public:
  Inventory();

  void addMovie(shared_ptr<Movie> movie);
  shared_ptr<Movie> findMovie(char genre, const string &key) const;
  void displayInventory(ostream &out) const;
};

#endif