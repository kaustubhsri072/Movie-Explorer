#ifndef COMEDY_H
#define COMEDY_H

#include "movie.h"
#include <memory>
#include <string>

using namespace std;

class Comedy : public Movie {
private:
  static bool registered;
  static bool registerSelf();

public:
  Comedy(int stock, const string &director, const string &title, int year);

  static shared_ptr<Movie> create(const string &line);

  char getGenreCode() const override;
  string getKey() const override;
  string getDisplayString() const override;
  void display(ostream &out) const override;
  bool comesBefore(const Movie &other) const override;
  const char *genreName() const override;
};

#endif