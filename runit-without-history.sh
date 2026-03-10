#!/bin/bash

# Compile and run without History command
# This demonstrates self-registration pattern

# Timestamp for starting this script
date

echo "====================================================="
echo "Compiling without History command"
echo "====================================================="

# delete a.out, do not give any errors if it does not exist
rm ./a.out 2>/dev/null

g++ -std=c++11 -g -Wall -Wextra -Wno-sign-compare \
  main.cpp store.cpp store_test.cpp inventory.cpp customer.cpp \
  movie.cpp classics.cpp comedy.cpp drama.cpp dvd.cpp \
  borrow.cpp return.cpp showinventory.cpp \
  commandfactory.cpp moviefactory.cpp mediafactory.cpp \
  customerloader.cpp movieloader.cpp commandprocessor.cpp

if [ $? -eq 0 ]; then
  echo "====================================================="
  echo "Compiled successfully without History"
  echo "Running program..."
  echo "====================================================="
  ./a.out data4movies.txt data4customers.txt data4commands.txt
else
  echo "====================================================="
  echo "Compilation failed"
  echo "====================================================="
  exit 1
fi

# Remove the executable
rm -rf ./a.out* 2>/dev/null

date

echo "====================================================="
echo "Program completed successfully without History command"
echo "This demonstrates self-registration design pattern"
echo "====================================================="