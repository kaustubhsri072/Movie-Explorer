#ifndef COMMANDPROCESSOR_H
#define COMMANDPROCESSOR_H

#include <string>
#include <vector>

using namespace std;

class Inventory;
class Customer;

class CommandProcessor {
public:
  static void processCommands(const string &filename, Inventory &inventory,
                              vector<Customer> &customers);
};

#endif