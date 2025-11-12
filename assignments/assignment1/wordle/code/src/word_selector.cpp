#include "word_selector.h"

#include <algorithm>
#include <fstream>
#include <random>
#include <string>

#include "absl/strings/str_cat.h"
#include "absl/strings/string_view.h"
#include "utils.h"

namespace wordle {

// Static factory function
absl::StatusOr<WordSelector> WordSelector::Create(
    std::string_view words_file_name, std::string_view selection_file_name,
    std::string_view hardcoded_word) {
  // Check hardcoded word length if provided
  if (!hardcoded_word.empty() &&
      static_cast<int>(hardcoded_word.size()) != constants::kWordLength) {
    return absl::InvalidArgumentError(absl::StrCat(
        "Hardcoded word '", hardcoded_word,
        "' has invalid length. Expected length: ", constants::kWordLength,
        ", Actual length: ", hardcoded_word.size()));
  }

  // Read words from files
  absl::StatusOr<std::vector<std::string>> words_result =
      utils::ReadWordsFromFile(words_file_name, constants::kWordLength,
                               /*to_upper=*/true);

  if (!words_result.ok()) {
    return words_result.status();
  }

  if (words_result->empty()) {
    return absl::InvalidArgumentError(absl::StrCat(
        "Word list is empty or no words of length ", constants::kWordLength,
        " found in file: ", words_file_name));
  }

  // Technically unnecessary since word lists for this assignment are already
  // sorted, but good practice to ensure sortedness before binary search.
  std::sort(words_result->begin(), words_result->end());

  // If selection list is unnecessary, skip it
  if (!hardcoded_word.empty() || selection_file_name.empty()) {
    std::vector<std::string> empty_selection_list;
    return WordSelector(std::move(*words_result),
                        std::move(empty_selection_list), hardcoded_word);
  }

  // Read selection words
  absl::StatusOr<std::vector<std::string>> selection_result =
      utils::ReadWordsFromFile(selection_file_name, constants::kWordLength,
                               true);

  if (!selection_result.ok()) {
    return selection_result.status();
  }

  if (selection_result->empty()) {
    return absl::InvalidArgumentError(absl::StrCat(
        "Selection word list is empty or no words of length ",
        constants::kWordLength, " found in file: ", selection_file_name));
  }

  // Return the constructed WordSelector
  return WordSelector(std::move(*words_result), std::move(*selection_result),
                      hardcoded_word);
}

// Private constructor
WordSelector::WordSelector(std::vector<std::string> words,
                           std::vector<std::string> selection_words,
                           std::string_view hardcoded_word, int seed)
    : words_(std::move(words)),
      selection_words_(std::move(selection_words)),
      hardcoded_word_(utils::ToUpperCase(hardcoded_word)),
      is_hardcoded_(!hardcoded_word.empty()),
      has_selection_list_(!selection_words_.empty()) {
  // Initialize the random number generator
  if (seed >= 0) {
    random_generator_ = std::mt19937(seed);
  } else {
    std::random_device rd;
    random_generator_ = std::mt19937(rd());
  }
}

std::string WordSelector::NextWord() {
  if (is_hardcoded_) {
    return hardcoded_word_;
  }

  if (has_selection_list_) {
    std::uniform_int_distribution<size_t> dist(0, selection_words_.size() - 1);
    return selection_words_[dist(random_generator_)];
  }

  std::uniform_int_distribution<size_t> dist(0, words_.size() - 1);
  return words_[dist(random_generator_)];
}

bool WordSelector::InWordbank(std::string_view word) const {
  if (word.size() != constants::kWordLength) {
    return false;
  }
  // Use binary search on the sorted list
  return utils::contains(words_, word);
}

}  // namespace wordle