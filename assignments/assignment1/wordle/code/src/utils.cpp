#include "utils.h"

#include <algorithm>
#include <fstream>
#include <iostream>

#include "absl/log/log.h"
#include "absl/strings/str_cat.h"

namespace wordle::utils {

/// @brief Recursive Binary Search
bool contains(const std::vector<std::string>& words, std::string_view needle,
              int left, int right) {
  if (left > right) {
    return false;
  }

  int mid = left + (right - left) / 2;
  if (words[mid] == needle) {
    return true;
  } else if (words[mid] < needle) {
    return contains(words, needle, mid + 1, right);
  } else {
    return contains(words, needle, left, mid - 1);
  }
}

bool contains(const std::vector<std::string>& words, std::string_view needle) {
  return contains(words, needle, 0, words.size() - 1);
}

absl::StatusOr<std::vector<std::string>> ReadWordsFromFile(
    std::string_view filename, int word_length, bool to_upper) {
  // std::ifstream needs a null-terminated string, so construct std::string.
  std::ifstream file(filename.data());

  // File open error check
  if (!file) {
    return absl::NotFoundError(absl::StrCat("Could not open file: ", filename));
  }

  std::vector<std::string> words;
  std::string line;

  // Read words line by line
  while (std::getline(file, line)) {
    // Word length mismatch check
    if (word_length > 0 && static_cast<int>(line.size()) != word_length) {
      LOG(WARNING) << "Skipping word '" << line << "'. "
                   << "Expected length: " << word_length << ", "
                   << "Actual length: " << line.size();
      continue;
    }

    // Force case conversion if needed
    if (to_upper) {
      line = ToUpperCase(line);
    }

    words.push_back(line);
  }

  if (words.empty()) {
    // Return an error if the file was empty or had no valid words
    return absl::InvalidArgumentError(
        absl::StrCat("Word list in '", filename, "' is empty or invalid."));
  }

  // On success, return the vector of words
  return words;
}

std::string ToUpperCase(std::string_view input) {
  std::string result(input);
  std::transform(result.begin(), result.end(), result.begin(), ::toupper);
  return result;
}

std::unordered_map<char, int> BuildCharFrequencyMap(std::string_view input) {
  std::unordered_map<char, int> frequency_map;
  for (char c : input) {
    ++frequency_map[c];
  }
  return frequency_map;
}

}  // namespace wordle::utils