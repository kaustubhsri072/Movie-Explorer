#include "customer.h"
#include <ostream>

using namespace std;

Customer::Customer(int id, const string &last, const string &first)
    : customerId(id), lastName(last), firstName(first) {}

int Customer::getId() const { return customerId; }

string Customer::getName() const { return lastName + " " + firstName; }

void Customer::addTransaction(const string &movieKey, char genreCode,
                              bool isBorrow) {
  history.push_back(Transaction{movieKey, genreCode, isBorrow});
}

void Customer::displayHistory(std::ostream &out) const {
  out << "History for " << customerId << " " << getName() << ":\n";
  if (history.empty()) {
    out << "No history for " << getName() << "\n";
    return;
  }

  for (const auto &t : history) {
    out << (t.isBorrow ? "Borrow " : "Return ") << getName() << " "
        << t.movieKey << "\n";
  }
}

const vector<Transaction> &Customer::getHistory() const { return history; }