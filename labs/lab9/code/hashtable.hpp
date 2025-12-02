#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <cstdint>
#include <iostream>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename K, typename V>
class HashTable {
 public:
  HashTable();
  ~HashTable();
  void insert(K key, V value);
  V find(K key);
  void remove(K key);
  size_t size();
  bool empty();

 private:
  std::vector<std::map<K, V> > table;
  void resize();
  size_t size_;
  size_t alpha;
  uint64_t hash(K key);
};

template <typename K, typename V>
HashTable<K, V>::HashTable() {
  table.resize(1);
  alpha = 1;
  size_ = 0;
};

template <typename K, typename V>
HashTable<K, V>::~HashTable(){};

template <typename K, typename V>
uint64_t HashTable<K, V>::hash(K key) {
  std::hash<K> hasher;
  return hasher(key);
}

template <typename K, typename V>
void HashTable<K, V>::insert(K key, V value) {
  // Check if we need to resize
  if ((size_ + 1) / table.size() >= alpha) {
    resize();
  }

  // Find the index for the key
  size_t idx = hash(key) % table.size();

  // Insert into the map at that index
  table[idx][key] = value;

  // Increment size
  size_++;
}

template <typename K, typename V>
V HashTable<K, V>::find(K key) {
  // Get the index
  size_t idx = hash(key) % table.size();

  // Check if the key exists
  if (table[idx].count(key) > 0) {
    return table[idx][key];
  }

  throw std::range_error("Key not found.");
}

template <typename K, typename V>
void HashTable<K, V>::remove(K key) {
  // Get the index
  size_t idx = hash(key) % table.size();

  // Check if the key exists
  if (table[idx].count(key) > 0) {
    table[idx].erase(key);
    size_--;
    return;
  }

  throw std::range_error("Key not found.");
}

template <typename K, typename V>
size_t HashTable<K, V>::size() {
  return size_;
}

template <typename K, typename V>
bool HashTable<K, V>::empty() {
  return size_ == 0;
}

template <typename K, typename V>
void HashTable<K, V>::resize() {
  std::cout << "resizing " << table.size() << " -> " << table.size() * 2
            << std::endl;

  // Make a copy of the existing table
  std::vector<std::map<K, V> > old_table = table;

  // Clear and resize table to 2x
  table.resize(0);
  table.resize(2 * old_table.size());

  // Reset size
  size_ = 0;

  // Re-insert all items from old_table
  for (size_t i = 0; i < old_table.size(); i++) {
    std::map<K, V>& m = old_table[i];
    for (auto it = m.begin(); it != m.end(); ++it) {
      insert(it->first, it->second);
    }
  }
}
#endif
