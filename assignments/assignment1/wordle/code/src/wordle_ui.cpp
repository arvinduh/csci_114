#include "wordle_ui.h"

#include <algorithm>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <vector>

namespace wordle {

TerminalUI::TerminalUI(Game* game, bool debug)
    : game_(game),
      show_debug_info_(debug),
      screen_handler_(ftxui::ScreenInteractive::Fullscreen()) {}

void TerminalUI::Reset() {
  game_->Reset();
  error_message_.clear();
  user_input_.clear();
}

ftxui::Element TerminalUI::OnRender() {
  // Create Error message line
  ftxui::Element error_line;
  if (error_message_.empty()) {
    error_line = ftxui::text("");
  } else {
    error_line = ftxui::text(error_message_) | ftxui::color(ftxui::Color::Red);
  }

  // Create Game Board table
  ftxui::Table game_table = GetTable();

  // Input prompt area
  ftxui::Element prompt_area;
  if (game_->gameState() != GameState::kOngoing) {
    prompt_area = ftxui::text("Press 'enter' for new game, or 'esc' to quit.");
  } else {
    prompt_area = ftxui::text("Enter a word (or 'quit' / 'new')");
  }

  // Assemble full layout
  ftxui::Elements layout_elements;

  // If debug info is enabled, show the target word
  if (show_debug_info_) {
    layout_elements.push_back(
        ftxui::text("Target Word: " + game_->targetWord()) |
        ftxui::color(ftxui::Color::Cyan));
  }

  // Main game layout
  layout_elements.push_back(error_line);
  layout_elements.push_back(ftxui::text(""));  // Spacer line.
  layout_elements.push_back(game_table.Render());
  layout_elements.push_back(ftxui::text(""));  // Spacer line.

  // If game is won, show congratulations
  if (game_->gameState() == GameState::kWon) {
    layout_elements.push_back(
        ftxui::text(
            "Congratulations! You got the word: " + game_->targetWord() + "!") |
        ftxui::color(ftxui::Color::Green));
  }

  // If game is lost, reveal answer
  else if (game_->gameState() == GameState::kLost) {
    layout_elements.push_back(
        ftxui::text("Nice try! The correct word was: " + game_->targetWord()) |
        ftxui::color(ftxui::Color::Red));
  }

  // Add the prompt area
  layout_elements.push_back(prompt_area);

  // Return the full layout with debug info
  return ftxui::vbox(layout_elements);
}

bool TerminalUI::OnEvent(ftxui::Event event) {
  // If game state is over
  if (game_->gameState() != GameState::kOngoing) {
    // 'esc' quits the application.
    if (event == ftxui::Event::Escape) {
      screen_handler_.Exit();
      return true;
    }

    // 'enter' starts a new game.
    if (event == ftxui::Event::Return) {
      Reset();
      return true;
    }

    // Ignore other inputs.
    return false;
  }

  // Handle character input for building the guess.
  if (event.is_character()) {
    char input_char = event.input()[0];
    if (std::isalpha(input_char) &&
        user_input_.length() < constants::kWordLength) {
      user_input_ += input_char;
    }
    return true;
  }

  // Handle backspace to delete last character.
  if (event == ftxui::Event::Backspace) {
    if (!user_input_.empty()) {
      user_input_.pop_back();
    }
    return true;
  }

  // Handle 'enter' to submit the guess.
  if (event == ftxui::Event::Return) {
    error_message_.clear();

    // Handle special commands 'quit' and 'new'.
    std::string input_upper = user_input_;
    std::transform(input_upper.begin(), input_upper.end(), input_upper.begin(),
                   ::toupper);

    if (input_upper == "QUIT") {
      screen_handler_.Exit();
      return true;
    } else if (input_upper == "NEW") {
      Reset();
      return true;
    }

    // Evaluate the guess.
    absl::StatusOr<Guess> result = game_->EvaluateGuess(user_input_);
    if (!result.ok()) {
      error_message_ = result.status().message();
    } else {
      user_input_.clear();
    }
    return true;
  }

  // Return false for unhandled events
  return false;
}

void TerminalUI::Start() {
  // Create a renderer component that calls our OnRender method
  ftxui::Component component = ftxui::Renderer([this] { return OnRender(); });

  // Wrap it with event handling
  component = ftxui::CatchEvent(
      component, [this](ftxui::Event event) { return OnEvent(event); });

  // Run the interactive loop
  screen_handler_.Loop(component);
}

ftxui::Table TerminalUI::GetTable() {
  // Create game board table
  std::vector<std::vector<ftxui::Element>> table_cells;

  // For each row
  for (int i = 0; i < constants::kNumGuesses; ++i) {
    // Create a new row
    std::vector<ftxui::Element> row;

    // For each column in the row
    for (int j = 0; j < constants::kWordLength; ++j) {
      // Create a new cell
      ftxui::Element cell_content;

      // For all rows before the current guess, display the guessed letters.
      if (i < game_->currentIndex()) {
        wordle::Letter letter = game_->board()[i][j];
        std::string letter_str(1, letter.character);

        cell_content = ftxui::text(letter_str) |
                       ftxui::color(GetColor(letter.status)) | ftxui::bold |
                       ftxui::center;
      }

      // For the current guess row, display the letters being typed.
      else if (i == game_->currentIndex() &&
               game_->gameState() == GameState::kOngoing &&
               j < user_input_.length()) {
        std::string letter_str(1, std::toupper(user_input_[j]));
        cell_content = ftxui::text(letter_str) | ftxui::center;
      }

      // For future rows, display empty cells.
      else {
        cell_content = ftxui::text(" ") | ftxui::center;
      }

      row.push_back(cell_content);
    }

    // Add the completed row to the table.
    table_cells.push_back(row);
  }

  ftxui::Table game_table = ftxui::Table(table_cells);

  // Create a grid with separators and borders
  // Add separators between cells
  game_table.SelectAll().SeparatorVertical(ftxui::LIGHT);
  game_table.SelectAll().SeparatorHorizontal(ftxui::LIGHT);

  // Set cell size to be uniform
  game_table.SelectAll().DecorateCells(
      ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 3));
  game_table.SelectAll().DecorateCells(
      ftxui::size(ftxui::HEIGHT, ftxui::EQUAL, 1));

  // Add outer border around the entire table
  game_table.SelectAll().BorderTop(ftxui::LIGHT);
  game_table.SelectAll().BorderBottom(ftxui::LIGHT);
  game_table.SelectAll().BorderLeft(ftxui::LIGHT);
  game_table.SelectAll().BorderRight(ftxui::LIGHT);

  return game_table;
}

ftxui::Color TerminalUI::GetColor(LetterStatus state) {
  switch (state) {
    case LetterStatus::kCorrect:
      return ftxui::Color::GreenLight;
    case LetterStatus::kMisplaced:
      return ftxui::Color::YellowLight;
    case LetterStatus::kAbsent:
      return ftxui::Color::Red;
    default:
      return ftxui::Color::Default;
  }
}

}  // namespace wordle
