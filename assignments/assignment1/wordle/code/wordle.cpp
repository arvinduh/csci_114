//
//  wordle.cpp
//  wordle
//
//  Created by Andrew Goodney on 2/9/25.
//

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include "word_selector.h"
#include "wordle_game.h"
#include "wordle_ui.h"

// Define command line flags
ABSL_FLAG(bool, debug, false, "Prints the word at the top of the game.");
ABSL_FLAG(std::string, word, "", "Hardcodes the word in the game.");
ABSL_FLAG(std::string, full_words_file, "wordlist.txt",
          "Filename of file storing all valid words.");
ABSL_FLAG(std::string, select_words_file, "",
          "Filename of file storing words to select from.");

// Main function
int main(int argc, char* argv[]) {
  // Parse CLI args
  std::vector<char*> positional_args = absl::ParseCommandLine(argc, argv);

  // Create WordSelector
  absl::StatusOr<wordle::WordSelector> word_selector_result =
      wordle::WordSelector::Create(absl::GetFlag(FLAGS_full_words_file),
                                   absl::GetFlag(FLAGS_select_words_file),
                                   absl::GetFlag(FLAGS_word));

  // Check errors
  if (!word_selector_result.ok()) {
    std::cerr << "Error initializing WordSelector: "
              << word_selector_result.status().message() << std::endl;
    return 1;
  }

  // Create Game and UI
  wordle::WordSelector word_selector = *word_selector_result;
  wordle::Game game(&word_selector);
  wordle::TerminalUI user_interface(&game, absl::GetFlag(FLAGS_debug));

  // Start game
  user_interface.Start();

  return 0;
}
