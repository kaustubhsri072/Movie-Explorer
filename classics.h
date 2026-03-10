#ifndef CLASSICS_H
#define CLASSICS_H

#include "movie.h"
#include <memory>
#include <string>

using namespace std;

class Classics : public Movie {
public:
  Classics(int stock, const string &director, const string &title,
           const string &actor, int month, int year);

  static shared_ptr<Movie> create(const string &line);

  char getGenreCode() const override;
  string getKey() const override;
  string getDisplayString() const override;
  void display(ostream &out) const override;
  bool comesBefore(const Movie &other) const override;
  const char *genreName() const override;

  const string &getActor() const;
  int getMonth() const;

private:
  string actor;
  int month;

  static bool registered;
  static bool registerSelf();
};

#endif