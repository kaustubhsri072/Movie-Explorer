#include "movie.h"

using namespace std;

Movie::Movie(int stock, const string &director, const string &title, int year)
    : stock(stock), initialStock(stock), director(director), title(title),
      year(year) {}

int Movie::getStock() const { return stock; }
int Movie::getBorrowedCount() const { return initialStock - stock; }
const string &Movie::getDirector() const { return director; }
const string &Movie::getTitle() const { return title; }
int Movie::getYear() const { return year; }

void Movie::borrow() {
  if (stock > 0) {
    --stock;
  }
}

void Movie::returnMovie() { ++stock; }