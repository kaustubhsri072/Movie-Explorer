#include "commandprocessor.h"
#include "commandfactory.h"
#include "customer.h"
#include "inventory.h"
#include <fstream>
#include <iostream>

using namespace std;

void CommandProcessor::processCommands(const string &filename,
                                       Inventory &inventory,
                                       vector<Customer> &customers) {
  ifstream file(filename);
  if (!file) {
    cerr << "ERROR: Could not open " << filename << "\n";
    return;
  }

  string line;
  while (getline(file, line)) {
    if (line.empty()) {
      continue;
    }

    auto command = CommandFactory::instance().createCommand(line);
    if (command) {
      bool success = command->execute(inventory, customers);
      if (!success) {
        const string message = command->getErrorMessage();
        if (!message.empty()) {
          cerr << message << "\n";
        }
      }
    }
  }
}