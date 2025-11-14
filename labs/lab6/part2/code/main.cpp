//
//  main.cpp
//  part2
//
//  Created by Andrew Goodney on 3/26/25.
//
//  Performance data and graph:
//  https://docs.google.com/spreadsheets/d/1Fll61tGOHFEuUJkH2U4MGRqjsUYh3gp72OhT1j6xIr4/edit?usp=sharing

#include <chrono>
#include <functional>
#include <iostream>
#include <list>
#include <queue>
#include <random>
#include <vector>

// Stealing from lab5
#include "../../../lab5/src/constants.h"
#include "../../../lab5/src/timer.hpp"

std::random_device kRandomDevice;

void fillrandom(std::vector<int>& v) {
  std::default_random_engine engine(kRandomDevice());
  for (auto& item : v) {
    item = engine();
  }
}

int main(int argc, const char* argv[]) {
  std::vector<int> nums(100);
  fillrandom(nums);

  // Create priority queue from vector
  std::priority_queue<int> priq(nums.begin(), nums.end());
  std::list<int> lst;

  // Extract elements from priority queue into list
  while (!priq.empty()) {
    lst.push_front(priq.top());
    priq.pop();
  }

  // Print List
  std::cout << "Sorted values: ";
  for (const int& val : lst) {
    std::cout << val << " ";
  }
  std::cout << "\n\n";

  // Part 2: Measure timing for various sizes
  size_t size = 20000;
  std::vector<int> vector;

  std::function<void(int)> setup = [&](int i) {
    vector.clear();
    vector.resize(20000 * i);
    fillrandom(vector);
  };

  std::function<void(int)> operation = [&](int i) {
    std::priority_queue<int> pq(vector.begin(), vector.end());
    while (!pq.empty()) {
      pq.pop();
    }
  };

  std::function<size_t()> get_size = [&]() { return vector.size(); };

  std::cout << "Measuring priority queue (heap-sort) performance\n";
  lab5::measureRuntime(lab5::kIterations, setup, operation, get_size);

  return 0;
}
