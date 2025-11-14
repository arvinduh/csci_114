#include <functional>
#include <iostream>
#include <vector>

#include "../../src/constants.h"
#include "../../src/timer.hpp"

int main() {
  std::vector<int> v;

  std::function<void(int)> setup = [&](int i) {
    v.clear();
    v.resize(lab5::kInitialSize * i);
    v.reserve(2 * lab5::kInitialSize * i);
  };

  std::function<void(int)> operation = [&](int i) { v.insert(v.begin(), 42); };

  std::function<size_t()> get_size = [&]() { return v.size(); };

  std::cout << "Measuring vector insert-at-begin performance\n";
  lab5::measureRuntime(lab5::kIterations, setup, operation, get_size);
}
