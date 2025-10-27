#pragma once
#include <string>
#include <vector>

#include "absl/status/statusor.h"
#include "constants.h"
#include "word_selector.h"

namespace wordle {

enum class GameState { kOngoing, kWon, kLost };
enum class LetterStatus { kPending, kCorrect, kMisplaced, kAbsent };

struct Letter {
  char character = ' ';
  LetterStatus status = LetterStatus::kPending;
};

using Guess = std::array<Letter, constants::kWordLength>;
using Board = std::array<Guess, constants::kNumGuesses>;

class Game {
 public:
  explicit Game(WordSelector* word_selector);

  /// @brief Retrieves the current state of the game.
  GameState gameState() const;

  /// @brief Retrieves the current game board.
  Board board() const;

  /// @brief Retrieves the current guess index.
  int currentIndex() const;

  /// @brief Retrieves the current target word.
  std::string targetWord() const;

  /// @brief Evaluates a player's guess against the target word.
  ///
  /// The guess is validated and compared to the target word.
  /// Each letter in the guess is marked as correct, misplaced, or absent.
  /// The game state is updated accordingly.
  ///
  /// @param guess The player's guessed word.
  /// @return An Abseil StatusOr containing the evaluated Guess or an error.
  absl::StatusOr<Guess> EvaluateGuess(std::string_view guess);

  /// @brief Resets the game to start a new round.
  void Reset();

 private:
  /// @brief Validates the player's guess.
  ///
  /// Checks if the guess is of correct length and exists in the word bank.
  /// @param guess The player's guessed word.
  /// @return An Abseil Status indicating success or the type of validation
  /// error.
  absl::Status ValidateGuess(std::string_view guess);

  // Game progress
  GameState current_state_ = GameState::kOngoing;
  Board board_{};
  int current_guess_index_ = 0;

  // Word selection and target
  std::string target_word_;
  WordSelector* word_selector_;
};

}  // namespace wordle