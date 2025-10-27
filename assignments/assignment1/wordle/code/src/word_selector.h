#pragma once

#include <random>
#include <string>
#include <string_view>
#include <vector>

#include "absl/status/statusor.h"
#include "constants.h"

namespace wordle {

/// @brief Manages word selection and validation for the Wordle game.
///
/// This class handles loading word lists from files and provides
/// functions to select a target word and validate guesses.
class WordSelector {
 public:
  /// @brief Creates and initializes a new WordSelector.
  ///
  /// This factory function loads words from the specified files and
  /// returns a fully initialized object.
  ///
  /// @param words_file_name Path to the file containing all valid words.
  /// @param selection_file_name Path to the curated target words. If empty,
  ///        the main words_file_name will be used for selection.
  /// @param hardcoded_word A specific word to use (overrides file selection).
  /// @return An Abseil StatusOr containing the new WordSelector or an error.
  static absl::StatusOr<WordSelector> Create(
      std::string_view words_file_name, std::string_view selection_file_name,
      std::string_view hardcoded_word);

  /// @brief Selects and returns the next target word for a game.
  std::string NextWord();

  /// @brief Checks if a word exists in the valid word list.
  bool InWordbank(std::string_view word) const;

  // Explicitly defaulted special member functions
  WordSelector(const WordSelector&) = default;
  WordSelector& operator=(const WordSelector&) = default;
  WordSelector(WordSelector&&) = default;
  WordSelector& operator=(WordSelector&&) = default;

 private:
  /// @brief Private constructor. Use WordSelector::Create() instead.
  ///
  /// Makes a WordSelector with the provided word lists and settings.
  /// - Moves the provided word lists into the object.
  /// - Sets the hardcoded word and mode flags.
  /// - Initializes the random number generator, optionally with a seed.
  ///
  /// @param words Full list of valid words.
  /// @param selection_words List of words to select targets from.
  /// @param hardcoded_word A specific word to use (overrides selection).
  /// @param seed Optional seed for the random number generator.
  WordSelector(std::vector<std::string> words,
               std::vector<std::string> selection_words,
               std::string_view hardcoded_word, int seed = -1);

  // Mode flags
  bool is_hardcoded_ = false;
  bool has_selection_list_ = false;

  // Word lists
  std::vector<std::string> selection_words_;
  std::vector<std::string> words_;
  std::string hardcoded_word_;

  // Random number generator
  std::mt19937 random_generator_;
};

}  // namespace wordle
