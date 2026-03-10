#include "history.h"
#include "commandfactory.h"
#include "customer.h"
#include "inventory.h"
#include <iostream>
#include <sstream>

using namespace std;

bool History::registered = History::registerSelf();

bool History::registerSelf() {
  CommandFactory::instance().registerCommand('H', History::create);
  return true;
}

unique_ptr<Command> History::create(const string &line) {
  istringstream iss(line);
  char cmd;
  int custId;
  iss >> cmd >> custId;
  return unique_ptr<History>(new History(custId));
}

History::History(int customerId) : customerId(customerId) {}

bool History::execute(Inventory & /*inventory*/, vector<Customer> &customers) {
  Customer *customerPtr = nullptr;
  for (auto &c : customers) {
    if (c.getId() == customerId) {
      customerPtr = &c;
      break;
    }
  }

  if (customerPtr == nullptr) {
    cout << "ERROR: Customer ID not found." << '\n';
    return false;
  }

  customerPtr->displayHistory(cout);
  return true;
}

void History::setErrorMessage(const string &msg) { errorMessage = msg; }

string History::getErrorMessage() const { return errorMessage; }