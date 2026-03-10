#ifndef BORROW_H
#define BORROW_H

#include "command.h"
#include <memory>
#include <string>
#include <vector>

using namespace std;

class Borrow : public Command {
private:
  int customerId;
  char mediaType;
  char genreCode;
  string movieKey;
  string errorMessage;

  static bool registered;
  static bool registerSelf();
  static std::unique_ptr<Command> create(const string &line);

  Borrow(int customerId, char mediaType, char genreCode,
         const string &movieKey);

public:
  bool execute(Inventory &inventory, vector<Customer> &customers) override;
  void setErrorMessage(const string &msg) override;
  string getErrorMessage() const override;
};

#endif