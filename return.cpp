#include "return.h"
#include "commandfactory.h"
#include "customer.h"
#include "inventory.h"
#include "mediafactory.h"
#include "movie.h"
#include "moviefactory.h"
#include <iostream>
#include <sstream>

using namespace std;

bool Return::registered = Return::registerSelf();

bool Return::registerSelf() {
  CommandFactory::instance().registerCommand('R', Return::create);
  return true;
}

unique_ptr<Command> Return::create(const string &line) {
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

  return unique_ptr<Return>(new Return(custId, media, genre, key));
}

Return::Return(int customerId, char mediaType, char genreCode,
               const string &movieKey)
    : customerId(customerId), mediaType(mediaType), genreCode(genreCode),
      movieKey(movieKey) {}

bool Return::execute(Inventory &inventory, vector<Customer> &customers) {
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

  int borrowCount = 0;
  int returnCount = 0;
  const vector<Transaction> &history = customerPtr->getHistory();

  for (const auto &t : history) {
    if (t.genreCode == genreCode && t.movieKey == movie->getKey()) {
      if (t.isBorrow) {
        ++borrowCount;
      } else {
        ++returnCount;
      }
    }
  }

  if (borrowCount <= returnCount) {
    return false;
  }

  movie->returnMovie();
  customerPtr->addTransaction(movie->getKey(), genreCode, false);
  return true;
}

void Return::setErrorMessage(const string &msg) { errorMessage = msg; }

string Return::getErrorMessage() const { return errorMessage; }