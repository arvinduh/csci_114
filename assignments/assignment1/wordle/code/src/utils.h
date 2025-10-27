#pragma once

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "absl/status/statusor.h"

namespace wordle::utils {

/// @brief Checks if a sorted vector of words contains a specific word.
///
/// Behavior:
/// - Uses std::binary_search for O(log n) efficiency.
/// - Requires that the input vector `words` is already sorted.
///
/// @param words The sorted list of words to search.
/// @param needle The word to search for.
/// @return true if the word is found, false otherwise.
bool contains(const std::vector<std::string>& words, std::string_view needle);

/// @brief Reads words from a file, with optional filtering.
///
/// Behavior:
/// - Reads words from the specified file, one word per line.
/// - If word_length is provided, only includes words of that length.
/// - If force_uppercase is true, converts all words to uppercase.
///
/// @param filename The path to the file containing words.
/// @param word_length If > 0, only words of this length are included.
/// @param to_upper If true, converts all words to uppercase.
/// @return A StatusOr containing the vector of words or an error status
///         if the file cannot be opened or is empty.
absl::StatusOr<std::vector<std::string>> ReadWordsFromFile(
    std::string_view filename, int word_length = -1, bool to_upper = false);

/// @brief Converts a string to uppercase.
///
/// @param input The input string to convert.
/// @return A new string with all characters converted to uppercase.
std::string ToUpperCase(std::string_view input);

/// @brief Builds a frequency map of characters in the input string.
///
/// @param input The input string to analyze.
/// @return A map from characters to their frequency counts.
std::unordered_map<char, int> BuildCharFrequencyMap(std::string_view input);

}  // namespace wordle::utils