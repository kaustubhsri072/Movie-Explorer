#ifndef MOVIE_H
#define MOVIE_H

#include <iostream>
#include <string>

using namespace std;

class Movie {
protected:
  int stock;
  int initialStock;
  string director;
  string title;
  int year;
  int genreOrder;

public:
  Movie(int stock, const string &director, const string &title, int year,
        int genreOrder);
  virtual ~Movie() = default;

  virtual char getGenreCode() const = 0;
  virtual string getKey() const = 0;
  virtual void display(ostream &out) const = 0;
  virtual string getDisplayString() const = 0;

  virtual bool comesBefore(const Movie &other) const = 0;
  virtual const char *genreName() const = 0;

  int getStock() const;
  int getBorrowedCount() const;
  const string &getDirector() const;
  const string &getTitle() const;
  int getYear() const;
  int getGenreOrder() const;

  void borrow();
  void returnMovie();
};

#endif