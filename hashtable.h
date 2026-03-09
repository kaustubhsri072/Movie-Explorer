#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <functional>
#include <memory>
#include <string>
#include <vector>

using namespace std;

template <typename T> class HashTable {
private:
  enum class SlotState { EMPTY, OCCUPIED, DELETED };

  struct Entry {
    string key;
    shared_ptr<T> value;
    SlotState state = SlotState::EMPTY;
  };

  static const int TABLE_SIZE = 1009;
  vector<Entry> table;

  int hash(const string &key) const {
    return static_cast<int>(std::hash<string>{}(key) % TABLE_SIZE);
  }

public:
  HashTable() : table(TABLE_SIZE) {}

  void insert(const string &key, shared_ptr<T> value) {
    int idx = hash(key);
    int firstDeleted = -1;

    for (int probe = 0; probe < TABLE_SIZE; ++probe) {
      int i = (idx + probe) % TABLE_SIZE;
      if (table[i].state == SlotState::OCCUPIED && table[i].key == key) {
        table[i].value = value;
        return;
      }
      if (table[i].state == SlotState::DELETED && firstDeleted == -1) {
        firstDeleted = i;
      }
      if (table[i].state == SlotState::EMPTY) {
        int target = (firstDeleted == -1) ? i : firstDeleted;
        table[target].key = key;
        table[target].value = value;
        table[target].state = SlotState::OCCUPIED;
        return;
      }
    }
  }

  shared_ptr<T> find(const string &key) const {
    int idx = hash(key);

    for (int probe = 0; probe < TABLE_SIZE; ++probe) {
      int i = (idx + probe) % TABLE_SIZE;
      if (table[i].state == SlotState::EMPTY) {
        return nullptr;
      }
      if (table[i].state == SlotState::OCCUPIED && table[i].key == key) {
        return table[i].value;
      }
    }
    return nullptr;
  }

  bool contains(const string &key) const { return find(key) != nullptr; }

  bool remove(const string &key) {
    int idx = hash(key);

    for (int probe = 0; probe < TABLE_SIZE; ++probe) {
      int i = (idx + probe) % TABLE_SIZE;
      if (table[i].state == SlotState::EMPTY) {
        return false;
      }
      if (table[i].state == SlotState::OCCUPIED && table[i].key == key) {
        table[i].state = SlotState::DELETED;
        table[i].value.reset();
        table[i].key.clear();
        return true;
      }
    }
    return false;
  }
};

#endif