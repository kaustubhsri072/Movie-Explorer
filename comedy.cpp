#include "comedy.h"
#include "moviefactory.h"
#include <sstream>

using namespace std;

bool Comedy::registered = Comedy::registerSelf();

bool Comedy::registerSelf() {
  MovieFactory::instance().registerMovie('F', Comedy::create);
  return true;
}

shared_ptr<Movie> Comedy::create(const string &line) {
  istringstream iss(line);
  char code;
  char comma;
  int stock;
  int year;
  string director;
  string title;

  iss >> code >> comma >> stock >> comma;
  getline(iss, director, ',');
  getline(iss, title, ',');
  iss >> year;

  auto trim = [](string &s) {
    s.erase(0, s.find_first_not_of(" \t,"));
    s.erase(s.find_last_not_of(" \t,") + 1);
  };

  trim(director);
  trim(title);

  return make_shared<Comedy>(stock, director, title, year);
}

Comedy::Comedy(int stock, const string &director, const string &title, int year)
    : Movie(stock, director, title, year, 0) {}

char Comedy::getGenreCode() const { return 'F'; }

string Comedy::getKey() const {
  return getTitle() + ", " + to_string(getYear());
}

string Comedy::getDisplayString() const {
  return getTitle() + ", " + to_string(getYear()) + ", " + getDirector() +
         " (" + to_string(getStock()) + ") - Comedy";
}

void Comedy::display(ostream &out) const { out << getDisplayString() << '\n'; }

bool Comedy::comesBefore(const Movie &other) const {
  if (getTitle() != other.getTitle()) {
    return getTitle() < other.getTitle();
  }
  return getYear() < other.getYear();
}

const char *Comedy::genreName() const { return "Comedy"; }