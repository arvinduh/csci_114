//
//  wordle.cpp
//  wordle
//
//  Created by Andrew Goodney on 2/9/25.
//

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Game constants
constexpr int WORD_LENGTH = 5;
constexpr int NUM_GUESSES = 6;

// Define command line flags
ABSL_FLAG(bool, debug, false, "Prints the word at the top of the game.");
ABSL_FLAG(std::string, word, "", "Hardcodes the word in the game.");
ABSL_FLAG(std::string, full_words_file, "wordlist.txt",
          "Filename of file storing all valid words.");
ABSL_FLAG(std::string, select_words_file, "",
          "Filename of file storing words to select from.");

// Helper functions
bool contains(const std::vector<std::string> &words, std::string_view needle,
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

bool contains(const std::vector<std::string> &words, std::string_view needle) {
  return contains(words, needle, 0, words.size() - 1);
}

std::vector<std::string> ReadWordsFromFile(std::string_view filename) {
  std::ifstream file(filename.data());
  if (!file.is_open()) {
    std::cerr << "Could not open file: " << filename << std::endl;
    std::exit(1);
  }

  std::vector<std::string> words;
  std::string line;
  while (!file.eof()) {
    if (std::getline(file, line)) {
      words.push_back(line);
    }
  }
  return words;
}

// Word Selector Class
class WordSelector {
public:
  WordSelector(std::string_view file_name, std::string_view hardcoded_word)
      : hardcoded_word_(hardcoded_word),
        is_hardcoded_(!hardcoded_word_.empty()) {
    if (!is_hardcoded_) {
      words_ = ReadWordsFromFile(file_name);

      if (words_.empty()) {
        std::cerr << "Word list in '" << file_name << "' is empty."
                  << std::endl;
        std::exit(1);
      }
    }
  }

  std::string NextWord() {
    if (is_hardcoded_) {
      return hardcoded_word_;
    } else {
      return words_[rand() % words_.size()];
    }
  }

private:
  bool is_hardcoded_ = false;
  std::string hardcoded_word_;
  std::vector<std::string> words_;
};

// Main function
int main(int argc, char *argv[]) {
  // Parse CLI args
  std::vector<char *> positional_args = absl::ParseCommandLine(argc, argv);

  // Word Selection defaults to word list if not provided
  std::string select_words_file = absl::GetFlag(FLAGS_select_words_file);
  if (select_words_file.empty()) {
    select_words_file = absl::GetFlag(FLAGS_full_words_file);
  }

  WordSelector word_selector(select_words_file, absl::GetFlag(FLAGS_word));
  std::string word = word_selector.NextWord();

  // Flush buffer
  std::cout << std::endl;

  // Debug print the word
  if (absl::GetFlag(FLAGS_debug)) {
    std::cout << "The word is: " << word << '\n';
  }

  return 0;
}
