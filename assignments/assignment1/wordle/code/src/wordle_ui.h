#pragma once

#include <cstdint>
#include <ftxui/component/component_base.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/table.hpp>
#include <string>
#include <vector>

#include "wordle_game.h"

namespace wordle {

class TerminalUI : public ftxui::ComponentBase {
 public:
  /// @brief Constructs a TerminalUI instance.
  ///
  /// Performs initialization of the UI with the provided game instance
  /// and debug flag. Then sets up the screen handler for terminal output.
  /// Game starts on initialization.
  ///
  /// @param game Pointer to the Game instance to be managed by the UI.
  /// @param debug Boolean flag to enable or disable debug information display.
  explicit TerminalUI(Game* game, bool debug = false);

  /// @brief Renders the current state of the game UI.
  ///
  /// This method constructs and returns the FTXUI element representing the
  /// current state of the game, including the game board, error messages,
  /// input prompt, and optional debug information.
  ///
  /// @return The FTXUI element representing the UI.
  ftxui::Element OnRender() override;

  /// @brief Handles all user keyboard input events.
  ///
  /// This method processes keyboard events, updating the game state
  /// accordingly. It handles input for guesses, special commands like 'quit'
  /// and 'new'.
  ///
  /// @param event The keyboard event to handle.
  /// @return True if the event was handled, false otherwise.
  bool OnEvent(ftxui::Event event) override;

  /// @brief Starts the game
  ///
  /// This method initializes and starts the main game loop.
  void Start();

  /// @brief Resets all game state variables to their initial values.
  ///
  /// This method clears the current game state, error messages, and user input,
  /// effectively starting a new game session.
  void Reset();

 private:
  /// @brief Sets the color based on the letter status.
  /// @param state The status of the letter.
  /// @return The corresponding FTXUI color.
  ftxui::Color GetColor(LetterStatus state);

  /// @brief Constructs the game board table.
  /// @return The FTXUI table representing the game board.
  ftxui::Table GetTable();

  // Current state
  Game* game_;
  std::string user_input_;
  std::string error_message_;

  // Configuration
  const bool show_debug_info_ = false;

  // FTXUI Screen Handler
  ftxui::ScreenInteractive screen_handler_;
};

}  // namespace wordle