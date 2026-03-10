#include "borrow.h"
#include "commandfactory.h"
#include "customer.h"
#include "inventory.h"
#include "mediafactory.h"
#include "movie.h"
#include "moviefactory.h"
#include <iostream>
#include <sstream>

using namespace std;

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

  string key;
  getline(iss, key);
  if (!key.empty() && key[0] == ' ') {
    key = key.substr(1);
  }

  return unique_ptr<Borrow>(new Borrow(custId, media, genre, key));
}

Borrow::Borrow(int customerId, char mediaType, char genreCode,
               const string &movieKey)
    : customerId(customerId), mediaType(mediaType), genreCode(genreCode),
      movieKey(movieKey) {}

bool Borrow::execute(Inventory &inventory, vector<Customer> &customers) {
  errorMessage.clear();

  if (!MediaFactory::instance().isRegistered(mediaType)) {
    errorMessage = "Invalid media type " + string(1, mediaType) +
                   ", discarding line:  " + string(1, genreCode) + " " +
                   movieKey;
    return false;
  }

  if (!MovieFactory::instance().isRegistered(genreCode)) {
    errorMessage = "Invalid movie type " + string(1, genreCode) +
                   ", discarding line:  " + movieKey;
    return false;
  }

  Customer *customerPtr = nullptr;
  for (auto &c : customers) {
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

  shared_ptr<Movie> movie = inventory.findMovie(genreCode, movieKey);
  if (!movie) {
    errorMessage = "Invalid movie  for customer " + customerPtr->getName() +
                   ", discarding line: ";
    return false;
  }

  if (movie->getStock() <= 0) {
    cout << "==========================\n";
    cout << customerPtr->getName() << " cannot borrow " << movie->getTitle()
         << " (out of stock)\n";
    cout << "==========================\n";
    return false;
  }

  movie->borrow();
  customerPtr->addTransaction(movie->getKey(), genreCode, true);
  return true;
}

void Borrow::setErrorMessage(const string &msg) { errorMessage = msg; }

string Borrow::getErrorMessage() const { return errorMessage; }