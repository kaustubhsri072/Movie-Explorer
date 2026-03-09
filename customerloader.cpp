#include "customerloader.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void CustomerLoader::loadCustomers(const string &filename,
                                   vector<Customer> &customers) {
  ifstream file(filename);
  if (!file) {
    cerr << "ERROR: Cannot open " << filename << "\n";
    return;
  }

  string line;
  while (getline(file, line)) {
    if (line.empty()) {
      continue;
    }

    istringstream iss(line);
    int id;
    string lastName;
    string firstName;

    iss >> id >> lastName >> firstName;
    customers.emplace_back(id, lastName, firstName);
  }
}