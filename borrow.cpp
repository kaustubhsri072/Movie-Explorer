#include "borrow.h"
#include "commandfactory.h"
#include "customer.h"
#include "inventory.h"
#include "movie.h"
#include <iostream>
#include <sstream>

bool Borrow::registered = Borrow::registerSelf();

bool Borrow::registerSelf() {
  CommandFactory::instance().registerCommand('B', Borrow::create);
  return true;
}

unique_ptr<Command> Borrow::create(const string &line) {
  istringstream iss(line);
  char cmd;
  char media;
  char genre;
  int custId;
  iss >> cmd >> custId >> media >> genre;
  string movieKey;
  getline(iss, movieKey);
  if (!movieKey.empty() && movieKey[0] == ' ') {
    movieKey = movieKey.substr(1);
  }
  return unique_ptr<Borrow>(new Borrow(custId, media, genre, movieKey));
}

Borrow::Borrow(int customerId, char mediaType, char genreCode,
               const string &movieKey)
    : customerId(customerId), mediaType(mediaType), genreCode(genreCode),
      movieKey(movieKey) {}

bool Borrow::execute(Inventory &inventory, vector<Customer> &customers) {
  errorMessage.clear();

  if (mediaType != 'D') {
    errorMessage = "Invalid media type " + string(1, mediaType) +
                   ", discarding line:  " + string(1, genreCode) +
                   (movieKey.empty() ? "" : " " + movieKey);
    return false;
  }

  if (genreCode != 'F' && genreCode != 'D' && genreCode != 'C') {
    errorMessage = "Invalid movie type " + string(1, genreCode) +
                   ", discarding line:  " + movieKey;
    return false;
  }

  Customer *customerPtr = nullptr;
  for (auto &c : customers) { // must be reference
    if (c.getId() == customerId) {
      customerPtr = &c;
      break;
    }
  }

  if (customerPtr == nullptr) {
    errorMessage = "Invalid customer ID " + to_string(customerId) +
                   ", discarding line:  " + string(1, mediaType) + " " +
                   string(1, genreCode) + " " + movieKey;
    return false;
  }

  auto movie = inventory.findMovie(genreCode, movieKey);
  if (movie == nullptr) {
    errorMessage = "Invalid movie  for customer " + customerPtr->getName() +
                   ", discarding line: ";
    return false;
  }

  if (movie->getStock() <= 0) {
    cout << "==========================\n";
    cout << customerPtr->getName() << " could NOT borrow " << movie->getTitle()
         << ", out of stock: \n";
    cout << "==========================\n";
    return false;
  }

  movie->borrow();
  customerPtr->addTransaction(movie->getKey(), genreCode, true);
  return true;
}

void Borrow::setErrorMessage(const string &msg) { errorMessage = msg; }

string Borrow::getErrorMessage() const { return errorMessage; }