#ifndef HISTORY_H
#define HISTORY_H

#include "command.h"
#include <memory>
#include <string>

using namespace std;

class History : public Command {
private:
  int customerId;
  string errorMessage;

  static bool registered;
  static bool registerSelf();

public:
  explicit History(int customerId);

  static unique_ptr<Command> create(const string &line);

  bool execute(Inventory &inventory, vector<Customer> &customers) override;
  void setErrorMessage(const string &msg) override;
  string getErrorMessage() const override;
};

#endif