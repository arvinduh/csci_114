//
//  main.cpp
//  part1a
//
//  Created by Andrew Goodney on 3/26/25.
//

#include <deque>
#include <iostream>
#include <limits>
#include <stack>
#include <vector>

std::vector<int> readNums() {
  std::vector<int> numbers;
  int value;

  // Prompt
  std::cout << "Enter integers (ctrl-d to finish):" << '\n';

  // While not EOF (ctrl-d)
  while (true) {
    // Read integer
    std::cin >> value;

    if (std::cin.eof()) {
      // Exit case: EOF detected
      break;
    } else if (std::cin.fail()) {
      // Invalid input, clear and continue
      std::cerr << "Invalid input detected. Clearing and continuing..." << '\n';
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    } else {
      // Valid input, add to vector
      numbers.push_back(value);
    }
  }

  return numbers;
}

int main(int argc, const char* argv[]) {
  // Read integers from user until EOF (ctrl-d)
  std::vector<int> numbers = readNums();

  // Print the vector in order
  std::cout << "\nOriginal order:\n";
  for (const int& num : numbers) {
    std::cout << num << " ";
  }
  std::cout << std::endl;

  // Use stack to reverse the order
  std::stack<int> reverser(std::deque<int>(numbers.begin(), numbers.end()));

  // Print in reverse order by popping from stack
  std::cout << "\nReversed order:\n";
  while (!reverser.empty()) {
    std::cout << reverser.top() << " ";
    reverser.pop();
  }
  std::cout << std::endl;

  return 0;
}
