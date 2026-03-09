#ifndef SHOWINVENTORY_H
#define SHOWINVENTORY_H

#include "command.h"
#include <memory>
#include <string>

using namespace std;

class ShowInventory : public Command {
private:
  string errorMessage;
  static bool registered;
  static bool registerSelf();

public:
  ShowInventory() = default;
  static unique_ptr<Command> create(const string &line);

  bool execute(Inventory &inventory, vector<Customer> &customers) override;
  void setErrorMessage(const string &msg) override;
  string getErrorMessage() const override;
};

#endif