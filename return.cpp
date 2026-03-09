#include "return.h"
#include "commandfactory.h"
#include "customer.h"
#include "inventory.h"
#include "movie.h"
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
  string movieKey;
  getline(iss, movieKey);
  if (!movieKey.empty() && movieKey[0] == ' ') {
    movieKey = movieKey.substr(1);
  }
  return unique_ptr<Return>(new Return(custId, media, genre, movieKey));
}

Return::Return(int customerId, char mediaType, char genreCode,
               const string &movieKey)
    : customerId(customerId), mediaType(mediaType), genreCode(genreCode),
      movieKey(movieKey) {}

bool Return::execute(Inventory &inventory, vector<Customer> &customers) {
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

  auto movie = inventory.findMovie(genreCode, movieKey);
  if (!movie) {
    errorMessage = "Invalid movie  for customer " + customerPtr->getName() +
                   ", discarding line: ";
    return false;
  }

  movie->returnMovie();
  customerPtr->addTransaction(movie->getKey(), genreCode, false);
  return true;
}

void Return::setErrorMessage(const string &msg) { errorMessage = msg; }

string Return::getErrorMessage() const { return errorMessage; }