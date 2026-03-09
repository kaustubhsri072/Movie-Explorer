#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>

using namespace std;

class Inventory;
class Customer;

class Command {
public:
  virtual ~Command() = default;
  virtual bool execute(Inventory &inventory, vector<Customer> &customers) = 0;
  virtual void setErrorMessage(const string &msg) = 0;
  virtual string getErrorMessage() const = 0;
};

#endif