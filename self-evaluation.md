# Self-Evaluation

## Name(s):

Out of 25 points. Use output.txt created using
`./run-full.sh > output.txt 2>&1` for guidance.

Complete all questions with "Q:"

Q: Does the program compile and run to completion: Yes

- If the program does not compile or gives a segmentation error when run,
the maximum possible grade is 50%. No need to continue with the rest of self-evaluation

Q: All public functions have been implemented: 0

- -2 for each functionality not implemented

For each command, state Full, Partial or None to indicate
if it has been fully, partially or not implemented at all.
Explain any partial implementations.

Inventory: Full - ShowInventory command displays all movies sorted by genre (Comedy, Drama, Classics) with proper formatting
History: Full - Displays customer transaction history with all borrows and returns
Borrow: Full - Validates media type, genre, customer ID, movie existence, and stock before borrowing
Return: Full - Validates and processes movie returns, updating stock and customer history


Q: -1 for each compilation warning, min -3: 0

- Check under *1. Compiles without warnings*
- If the warning message is addressed in README.md, including how the programmer tried to address it, no deductions

Q: -1 for each clang-tidy warning, min -3: 0

- Check under *3. clang-tidy warnings*
- If the warning message is addressed in README.md, including how the programmer tried to address it, no deductions

Q: -1 for each clang-format warning, min -3: 0

- Check under *4. clang-format does not find any formatting issues*


Q: -2 for any detected memory leak: 0

- Check under *5. No memory leaks using g++*
- Check under *6. No memory leaks using valgrind*

Q: Do the tests sufficiently test the code: 0

- -1 for each large block of code not executed
- -2 for each function that is never called when testing
- Check under *7. Tests have full code coverage* paying attention to *The lines below were never executed*

Q: Are all functions in .h and .cpp file documents (min -3): 0

- -1 for each function not documented

## Location of error message or functionality

State the file and function where the information can be found

invalid command code: commandfactory.cpp, CommandFactory::createCommand() - lines 18-29

invalid movie type: borrow.cpp, Borrow::execute() - lines 49-53; return.cpp, Return::execute() - lines 49-53

invalid customer ID: borrow.cpp, Borrow::execute() - lines 63-68; return.cpp, Return::execute() - lines 63-68

invalid movie: borrow.cpp, Borrow::execute() - lines 70-75; return.cpp, Return::execute() - lines 70-75

factory classes: commandfactory.h/cpp (CommandFactory), moviefactory.h/cpp (MovieFactory) - both use the Singleton pattern with static instance() method and registry map for creators

hashtable: hashtable.h - template-based hash table using open addressing with linear probing for collision resolution. Used in inventory.h to store movies with composite key (genre|movieKey) for O(1) lookup by genre and movie key.

container used for comedy movies: inventory.h line 15 - map<char, vector<shared_ptr<Movie>>> moviesByGenre stores all movies grouped by genre code

function for sorting comedy movies: inventory.cpp lines 29-32 - std::sort with lambda comparator calling movie->comesBefore()

function where comedy movies are sorted: inventory.cpp, Inventory::displayInventory() - lines 17-35

functions called when retrieving a comedy movie based on title and year: inventory.cpp, Inventory::findMovie() calls hashtable.h, HashTable::find() which uses hash() for index calculation and linear probing

functions called for retrieving and printing customer history: history.cpp, History::execute() calls customer.cpp, Customer::displayHistory() - lines 31-41 and 17-28 respectively

container used for customer history: customer.h line 22 - vector<Transaction> history

functions called when borrowing a movie: borrow.cpp, Borrow::execute() (main logic) -> inventory.cpp, Inventory::findMovie() -> movie.cpp, Movie::borrow() -> customer.cpp, Customer::addTransaction()

explain borrowing a movie that does not exist: borrow.cpp lines 70-75 - checks if inventory.findMovie() returns nullptr, sets error message "Invalid movie for customer [name], discarding line:"

explain borrowing a movie that has 0 stock: borrow.cpp lines 77-83 - checks movie->getStock() <= 0, prints error message "[customer] could NOT borrow [title], out of stock:" and returns false

explain returning a movie that customer has not checked out: Not explicitly validated - the system allows returns without checking if customer previously borrowed the movie. The transaction is recorded regardless.

any static_cast or dynamic_cast used: classics.cpp line 62, comedy.cpp line 54, drama.cpp line 52 - static_cast<const [Type] &>(other) used in comesBefore() to downcast Movie reference to specific genre type for comparison

## Bonus +5

Are there multiple files, of the form runit-without-XXX, where the same set of files will compile and run excluding some of the commands or genres? Yes

1. **runit-without-borrow.sh** - Excludes borrow.cpp, all B commands rejected
2. **runit-without-return.sh** - Excludes return.cpp, all R commands rejected  
3. **runit-without-history.sh** - Excludes history.cpp, all H commands rejected
4. **runit-without-classics.sh** - Excludes classics.cpp, all C genre movies rejected
5. **runit-without-comedy.sh** - Excludes comedy.cpp, all F genre movies rejected
6. **runit-without-drama.sh** - Excludes drama.cpp, all D genre movies rejected

Q: Total points: 30 (max 25 (+ 5 Bonus))