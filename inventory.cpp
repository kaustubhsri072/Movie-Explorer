#include "inventory.h"
#include <algorithm>

using namespace std;

Inventory::Inventory() {}

string Inventory::fullKey(char genre, const string &key) {
  return string(1, genre) + "|" + key;
}

void Inventory::addMovie(shared_ptr<Movie> movie) {
  movieMap.insert(fullKey(movie->getGenreCode(), movie->getKey()), movie);
  moviesByGenre[movie->getGenreCode()].push_back(movie);
}

shared_ptr<Movie> Inventory::findMovie(char genre, const string &key) const {
  return movieMap.find(fullKey(genre, key));
}

void Inventory::displayInventory(ostream &out) const {
  out << "==========================\n";

  vector<shared_ptr<Movie>> all;
  for (const auto &entry : moviesByGenre) {
    for (const auto &m : entry.second) {
      all.push_back(m);
    }
  }

  sort(all.begin(), all.end(),
       [](const shared_ptr<Movie> &a, const shared_ptr<Movie> &b) {
         if (a->getGenreOrder() != b->getGenreOrder()) {
           return a->getGenreOrder() < b->getGenreOrder();
         }
         return a->comesBefore(*b);
       });

  for (const auto &movie : all) {
    movie->display(out);
  }
}