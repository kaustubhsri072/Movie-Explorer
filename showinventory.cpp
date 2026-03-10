#include "showinventory.h"
#include "commandfactory.h"
#include "inventory.h"
#include <iostream>

using namespace std;

bool ShowInventory::registered = ShowInventory::registerSelf();

bool ShowInventory::registerSelf() {
  CommandFactory::instance().registerCommand('I', ShowInventory::create);
  return true;
}

unique_ptr<Command> ShowInventory::create(const string & /*unused*/) {
  return unique_ptr<ShowInventory>(new ShowInventory());
}

bool ShowInventory::execute(Inventory &inventory,
                            vector<Customer> & /*customers*/) {
  inventory.displayInventory(cout);
  return true;
}

void ShowInventory::setErrorMessage(const string &msg) { errorMessage = msg; }

string ShowInventory::getErrorMessage() const { return errorMessage; }