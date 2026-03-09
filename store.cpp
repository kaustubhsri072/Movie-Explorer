#include "store.h"
#include "commandprocessor.h"
#include "customerloader.h"
#include "movieloader.h"

using namespace std;

void Store::loadMovies(const string &filename) {
  MovieLoader::loadMovies(filename, inventory);
}

void Store::loadCustomers(const string &filename) {
  CustomerLoader::loadCustomers(filename, customers);
}

void Store::processCommands(const string &filename) {
  CommandProcessor::processCommands(filename, inventory, customers);
}

Inventory &Store::getInventory() { return inventory; }

vector<Customer> &Store::getCustomers() { return customers; }