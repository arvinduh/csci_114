#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

random_device r;

void fillrandom(vector<int>& v) {
  default_random_engine e(r());
  for (auto& item : v) {
    item = e();
  }
}

int main() {
  int size = 2000000;
  for (int i = 1; i < 20; i++) {
    vector<int> v;

    // 1. Resize the vector to size*i
    v.resize(size * i);

    // 2. Reserve 2*size*i (so we don't resize)
    v.reserve(2 * size * i);

    // 3. Fill with random values
    fillrandom(v);

    // 4. log the start time
    const auto start = std::chrono::steady_clock::now();

    sort(v.begin(), v.end());

    // 5. log the stop time and calculate the diff
    const auto end = std::chrono::steady_clock::now();
    const std::chrono::duration<double> diff = end - start;

    cout << "Sorting vector for size " << v.size() << ": ";
    cout << diff.count() << endl;
  }
}
