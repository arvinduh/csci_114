#include <functional>
#include <iostream>
#include <list>

#include "../../src/constants.h"
#include "../../src/timer.hpp"

int main() {
  size_t size = 100000;
  std::list<int> my_list;
  std::function<void(int)> setup = [&](int x) { my_list.resize(size * x); };

  std::function<void(int)> operation = [&](int x) {
    for (auto it = my_list.begin(); it != my_list.end(); ++it) {
      // Skip
    }
  };

  std::function<size_t()> get_size = [&]() { return my_list.size(); };

  std::cout << "Measuring linked list iteration performance\n";
  lab5::measureRuntime(lab5::kIterations, setup, operation, get_size);
}
