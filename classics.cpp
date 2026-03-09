#include "classics.h"
#include "moviefactory.h"
#include <sstream>

using namespace std;

bool Classics::registered = Classics::registerSelf();

bool Classics::registerSelf() {
  MovieFactory::instance().registerMovie('C', Classics::create);
  return true;
}

shared_ptr<Movie> Classics::create(const string &line) {
  istringstream iss(line);
  char code;
  char comma;
  int stock;
  int month;
  int year;
  string director;
  string title;
  string actorFirst;
  string actorLast;

  iss >> code >> comma >> stock >> comma;
  getline(iss, director, ',');
  getline(iss, title, ',');
  iss >> actorFirst >> actorLast >> month >> year;

  auto trim = [](string &s) {
    s.erase(0, s.find_first_not_of(" \t,"));
    s.erase(s.find_last_not_of(" \t,") + 1);
  };

  trim(director);
  trim(title);

  string actor = actorFirst + " " + actorLast;
  return make_shared<Classics>(stock, director, title, actor, month, year);
}

Classics::Classics(int stock, const string &director, const string &title,
                   const string &actor, int month, int year)
    : Movie(stock, director, title, year), actor(actor), month(month) {}

char Classics::getGenreCode() const { return 'C'; }

string Classics::getKey() const {
  // Match command format: month year actor
  return to_string(month) + " " + to_string(getYear()) + " " + actor;
}

string Classics::getDisplayString() const {
  return to_string(getYear()) + " " + to_string(month) + ", " + actor + ", " +
         getDirector() + ", " + getTitle() + " (" + to_string(getStock()) +
         ") - Classics";
}

void Classics::display(ostream &out) const {
  out << getDisplayString() << '\n';
}

bool Classics::comesBefore(const Movie &other) const {
  const Classics &o = static_cast<const Classics &>(other);
  if (getYear() != o.getYear()) {
    return getYear() < o.getYear();
  }
  if (month != o.month) {
    return month < o.month;
  }
  return actor < o.actor;
}

const char *Classics::genreName() const { return "Classics"; }

const string &Classics::getActor() const { return actor; }
int Classics::getMonth() const { return month; }