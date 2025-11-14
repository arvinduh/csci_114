#include <functional>
#include <iostream>
#include <list>

#include "../../src/constants.h"
#include "../../src/timer.hpp"

/// @brief  Access the element at index idx in linked list ll
///
/// @tparam T The type of elements in the linked list
///
/// @param ll The linked list
/// @param idx The index of the element to access
///
/// @return The element at the specified index
template <typename T>
T at(std::list<T>& ll, size_t idx) {
  // Get an iterator to the beginning of the list
  auto it = ll.begin();

  // Increment the iterator idx times
  for (size_t i = 0; i < idx; ++i) {
    ++it;
  }

  // Return the element at the specified index
  return *it;
}

int main() {
  size_t size = 1000;
  std::list<int> my_list;

  std::function<void(int)> setup = [&](int x) { my_list.resize(size * x); };

  std::function<void(int)> operation = [&](int x) {
    for (size_t i = 0; i < my_list.size(); ++i) {
      at<int>(my_list, i);
    }
  };

  std::function<size_t()> get_size = [&]() { return my_list.size(); };

  std::cout << "Measuring linked list access-by-index performance\n";
  lab5::measureRuntime(lab5::kIterations, setup, operation, get_size);
}
