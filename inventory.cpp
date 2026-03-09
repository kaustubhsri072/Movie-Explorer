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
  const vector<char> order = {'F', 'D', 'C'};

  out << "==========================\n";
  for (char genre : order) {
    auto it = moviesByGenre.find(genre);
    if (it == moviesByGenre.end() || it->second.empty()) {
      continue;
    }

    vector<shared_ptr<Movie>> v = it->second;
    sort(v.begin(), v.end(),
         [](const shared_ptr<Movie> &a, const shared_ptr<Movie> &b) {
           return a->comesBefore(*b);
         });

    for (const auto &movie : v) {
      movie->display(out);
    }
  }
}