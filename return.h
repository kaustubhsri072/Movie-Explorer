#ifndef RETURN_H
#define RETURN_H

#include "command.h"
#include <memory>
#include <string>
#include <vector>

using namespace std;

class Return : public Command {
private:
  int customerId;
  char mediaType;
  char genreCode;
  string movieKey;
  string errorMessage;

  static bool registered;
  static bool registerSelf();
  static std::unique_ptr<Command> create(const string &line);

public:
  Return(int customerId, char mediaType, char genreCode,
         const string &movieKey);

  bool execute(Inventory &inventory, vector<Customer> &customers) override;
  void setErrorMessage(const string &msg) override;
  string getErrorMessage() const override;
};

#endif