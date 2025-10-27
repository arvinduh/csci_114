#include "wordle_game.h"

#include "absl/strings/str_cat.h"
#include "utils.h"

namespace wordle {

Game::Game(WordSelector* word_selector) : word_selector_(word_selector) {
  Reset();
}

absl::StatusOr<Guess> Game::EvaluateGuess(std::string_view guess) {
  // Uppercase the guess
  std::string guess_str = utils::ToUpperCase(guess);

  // Validate guess
  absl::Status validation_status = ValidateGuess(guess_str);
  if (!validation_status.ok()) {
    return validation_status;
  }

  // Evaluate guess
  Guess result;

  // Get counts in target word
  std::unordered_map<char, int> counts =
      utils::BuildCharFrequencyMap(target_word_);

  // Track unset indices for second pass
  std::array<bool, constants::kWordLength> is_misplaced = {false};

  // First pass: correct and absent letters
  for (int i = 0; i < constants::kWordLength; ++i) {
    // Set character (use uppercase version)
    result[i].character = guess_str[i];

    // Check for correct and incorrect letters
    if (guess_str[i] == target_word_[i]) {
      result[i].status = LetterStatus::kCorrect;
      --counts[guess_str[i]];
    } else if (target_word_.find(guess_str[i]) == std::string::npos) {
      result[i].status = LetterStatus::kAbsent;
    } else {
      is_misplaced[i] = true;
    }
  }

  // Second pass: misplaced letters
  for (int i = 0; i < constants::kWordLength; ++i) {
    if (!is_misplaced[i]) {
      continue;
    }

    if (counts[guess_str[i]] > 0) {
      result[i].status = LetterStatus::kMisplaced;
      --counts[guess_str[i]];
    } else {
      result[i].status = LetterStatus::kAbsent;
    }
  }

  // Update board
  board_[current_guess_index_] = result;
  ++current_guess_index_;

  // Update game state
  if (guess_str == target_word_) {
    current_state_ = GameState::kWon;
  } else if (current_guess_index_ >= constants::kNumGuesses) {
    current_state_ = GameState::kLost;
  }

  return result;
}

absl::Status Game::ValidateGuess(std::string_view guess) {
  // Check game state
  if (current_state_ != GameState::kOngoing) {
    return absl::FailedPreconditionError("Game is already over.");
  }

  // Validate guess length
  if (static_cast<int>(guess.size()) > constants::kWordLength) {
    return absl::InvalidArgumentError(
        absl::StrCat("'", guess, "' is too long"));
  } else if (static_cast<int>(guess.size()) < constants::kWordLength) {
    return absl::InvalidArgumentError(
        absl::StrCat("'", guess, "' is too short"));
  }

  // Validate guess in wordbank
  if (!word_selector_->InWordbank(guess)) {
    return absl::InvalidArgumentError(
        absl::StrCat("'", guess, "' is not in the word bank."));
  }

  return absl::OkStatus();
}

void Game::Reset() {
  // Reset game state
  current_state_ = GameState::kOngoing;
  board_.fill(Guess{});
  current_guess_index_ = 0;

  // Select a new target word
  target_word_ = word_selector_->NextWord();
}

GameState Game::gameState() const { return current_state_; }
Board Game::board() const { return board_; }
int Game::currentIndex() const { return current_guess_index_; }
std::string Game::targetWord() const { return target_word_; }

}  // namespace wordle