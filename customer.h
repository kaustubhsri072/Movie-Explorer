#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>

using namespace std;

struct Transaction {
  string movieKey;
  char genreCode;
  bool isBorrow;
};

class Customer {
private:
  int customerId;
  string lastName;
  string firstName;
  vector<Transaction> history;

public:
  Customer(int id, const string &last, const string &first);

  int getId() const;
  string getName() const;
  void displayHistory(std::ostream &out) const;
  void addTransaction(const string &movieKey, char genreCode, bool isBorrow);
  const vector<Transaction> &getHistory() const;
};

#endif