#include "drama.h"
#include "moviefactory.h"
#include <sstream>

using namespace std;

bool Drama::registered = Drama::registerSelf();

bool Drama::registerSelf() {
  MovieFactory::instance().registerMovie('D', Drama::create);
  return true;
}

shared_ptr<Movie> Drama::create(const string &line) {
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

  return make_shared<Drama>(stock, director, title, year);
}

Drama::Drama(int stock, const string &director, const string &title, int year)
    : Movie(stock, director, title, year, 1) {}

char Drama::getGenreCode() const { return 'D'; }

string Drama::getKey() const { return getDirector() + ", " + getTitle(); }

string Drama::getDisplayString() const {
  return getDirector() + ", " + getTitle() + ", " + to_string(getYear()) +
         " (" + to_string(getStock()) + ") - Drama";
}

void Drama::display(ostream &out) const { out << getDisplayString() << '\n'; }

bool Drama::comesBefore(const Movie &other) const {
  if (getDirector() != other.getDirector()) {
    return getDirector() < other.getDirector();
  }
  return getTitle() < other.getTitle();
}

const char *Drama::genreName() const { return "Drama"; }