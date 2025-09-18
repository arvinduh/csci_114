//
//  lab1.cpp
//  lab1
//
//  Created by Andrew Goodney on 1/20/25.
//
#pragma once
#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

template <typename ValueType> void Print(const std::vector<ValueType> &values) {
  std::cout << "[";
  bool first = true;
  for (const auto &value : values) {
    if (!first) {
      std::cout << ", ";
    }
    std::cout << value;
    first = false;
  }
  std::cout << "]";
}

template <typename KeyType, typename ValueType>
void Print(const std::map<KeyType, ValueType> &map_data) {
  std::cout << "{";
  bool first = true;
  for (const auto &[key, value] : map_data) {
    if (!first) {
      std::cout << ", ";
    }
    std::cout << key << ": " << value;
    first = false;
  }
  std::cout << "}";
}

std::string MyReverse(const std::string &input_string) {
  return {input_string.rbegin(), input_string.rend()};
}

int main(int argc, const char *argv[]) {
  std::cout << "--- Vectors ---\n";

  // Create vector with numbers 1 to 10.
  std::vector<int> numbers(10);
  std::iota(numbers.begin(), numbers.end(), 1);

  // Print using the helper function.
  std::cout << "Vector contents: ";
  Print(numbers);
  std::cout << '\n';

  // Work with vector of strings.
  std::vector<std::string> words;
  std::string word;
  std::cout << "\nEnter words (enter -1 to stop):\n";
  while (std::cin >> word && word != "-1") {
    words.push_back(word);
  }

  std::cout << "Words entered: ";
  Print(words);
  std::cout << '\n';

  // Sort the words.
  std::sort(words.begin(), words.end());
  std::cout << "Sorted words: ";
  Print(words);
  std::cout << '\n';

  std::cout << "\n--- Maps ---\n";

  // Create map for names and ages.
  std::map<std::string, int> people;
  std::string name;
  int age;

  std::cout << "Enter names and ages (enter 'end 0' to stop):\n";
  while ((std::cin >> name >> age) && (name != "end" || age != 0)) {
    people[name] = age;
  }

  // Print using the helper function.
  std::cout << "Map contents: ";
  Print(people);
  std::cout << '\n';

  std::cout << "\n--- Strings ---\n";

  // String reversal and palindrome checking.
  std::cout << "Enter words to check (enter 'end' to stop):\n";
  while (std::cin >> word && word != "end") {
    std::string reversed_word = MyReverse(word);
    bool is_palindrome = (word == reversed_word);

    std::cout << "Your word reversed is: " << reversed_word << " and has "
              << word.length() << " letters and "
              << (is_palindrome ? "is" : "is not") << " a palindrome.\n";
  }

  return 0;
}