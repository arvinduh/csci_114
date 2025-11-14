#include <algorithm>
#include <functional>
#include <iostream>
#include <random>
#include <vector>

#include "../../src/constants.h"
#include "../../src/timer.hpp"

std::random_device r;

void fillrandom(std::vector<int>& v) {
  std::default_random_engine e(r());
  for (auto& item : v) {
    item = e();
  }
}

int main() {
  std::vector<int> v;

  std::function<void(int)> setup = [&](int i) {
    v.clear();
    v.resize(lab5::kInitialSize * i);
    v.reserve(2 * lab5::kInitialSize * i);
    fillrandom(v);
  };

  std::function<void(int)> operation = [&](int i) {
    std::sort(v.begin(), v.end());
  };

  std::function<size_t()> get_size = [&]() { return v.size(); };

  std::cout << "Measuring vector sort performance\n";
  lab5::measureRuntime(lab5::kIterations, setup, operation, get_size);
}
