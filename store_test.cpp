#include "store.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void testStore1() {
  // cout << "Start testStore1" << endl;
  string cfile = "testcommands-1.txt";
  stringstream out;
  ifstream fs(cfile);
  assert(fs.is_open());
  char commandType;
  string discard;
  while (fs >> commandType) {
    out << commandType;
    getline(fs, discard);
  }
  fs.close();
  string result = "IHHBRIBBIH";
  assert(out.str() == result);
  // cout << "End testStore1" << endl;
}

void testStore2() {
  // cout << "Start testStore2" << endl;
  // cout << "End testStore2" << endl;
}

void testStoreFinal() {
  // cout << "=====================================" << endl;
  // cout << "Start testStoreFinal" << endl;

  Store store;
  store.loadMovies("data4movies.txt");
  store.loadCustomers("data4customers.txt");
  store.processCommands("data4commands.txt");

  // cout << "End testStoreFinal" << endl;
  // cout << "=====================================" << endl;
}

void testAll() {
  testStore1();
  testStore2();
  testStoreFinal();
}