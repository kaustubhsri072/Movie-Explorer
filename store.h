#ifndef STORE_H
#define STORE_H

#include "customer.h"
#include "inventory.h"
#include <string>
#include <vector>

using namespace std;

class Store {
private:
  Inventory inventory;
  vector<Customer> customers;

public:
  Store() = default;

  void loadMovies(const string &filename);
  void loadCustomers(const string &filename);
  void processCommands(const string &filename);

  Inventory &getInventory();
  vector<Customer> &getCustomers();
};

#endif