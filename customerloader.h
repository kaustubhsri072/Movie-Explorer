#ifndef CUSTOMERLOADER_H
#define CUSTOMERLOADER_H

#include "customer.h"
#include <string>
#include <vector>

using namespace std;

class CustomerLoader {
public:
  static void loadCustomers(const string &filename,
                            vector<Customer> &customers);
};

#endif