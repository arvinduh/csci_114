#pragma once

/// @brief Constants used throughout the Wordle game.
///
/// This namespace contains game-wide constants such as word length and
/// number of allowed guesses. These constants help maintain consistency across
/// different modules of the application.
namespace wordle::constants {

/// @brief The fixed length of the target word in the game.
constexpr int kWordLength = 5;

/// @brief The maximum number of guesses a player is allowed.
constexpr int kNumGuesses = 6;

}  // namespace wordle::constants