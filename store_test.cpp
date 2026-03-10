#include "store.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void testStore1() {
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
}

void testStore2() {
  
}

void testStoreFinal() {
  Store store;
  store.loadMovies("data4movies.txt");
  store.loadCustomers("data4customers.txt");
  store.processCommands("data4commands.txt");
}

void testAll() {
  testStore1();
  testStore2();
  testStoreFinal();
}