//
//  main.cpp
//  part1b
//
//  Created by Andrew Goodney on 3/26/25.
//

#include <iostream>
#include <stack>

enum class BracketType { kOpening, kClosing, kInvalid };

BracketType getBracketType(char c) {
  switch (c) {
    case '(':
    case '[':
    case '{':
    case '<':
      return BracketType::kOpening;
    case ')':
    case ']':
    case '}':
    case '>':
      return BracketType::kClosing;
    default:
      return BracketType::kInvalid;
  }
}

char getMatchingBracket(char bracket) {
  switch (bracket) {
    // Openings
    case '(':
      return ')';
    case '[':
      return ']';
    case '{':
      return '}';
    case '<':
      return '>';

    // Closings
    case ')':
      return '(';
    case ']':
      return '[';
    case '}':
      return '{';
    case '>':
      return '<';

    // Invalid
    default:
      return '\0';  // Invalid case
  }
}

int main(int argc, const char* argv[]) {
  if (argc >= 3) {
    std::cout << "Too many arguments provided" << std::endl;
    return 1;
  }

  std::string input;
  if (argc == 2) {
    input = argv[1];
  } else {
    std::cout << "Enter a string of brackets/parens:\n>>> ";
    std::getline(std::cin, input);
  }

  std::stack<char> charStack;

  for (int i = 0; i < input.length(); ++i) {
    char currentChar = input[i];
    BracketType bracketType = getBracketType(currentChar);

    // If it's an opening bracket, push to stack
    if (bracketType == BracketType::kOpening) {
      charStack.push(currentChar);
      continue;
    }

    // If it's a closing bracket, check for matching opening bracket
    if (bracketType == BracketType::kClosing) {
      if (charStack.empty() ||
          charStack.top() != getMatchingBracket(currentChar)) {
        std::cout << "Error. Found " << currentChar << " at position " << i
                  << ", expecting " << getMatchingBracket(currentChar) << "."
                  << std::endl;
        return 0;
      } else {
        charStack.pop();
      }
      continue;
    }

    if (bracketType == BracketType::kInvalid) {
      std::cout << "Invalid character '" << currentChar << "' at position " << i
                << "." << std::endl;
      return 1;
    }
  }

  if (!charStack.empty()) {
    std::cout << "Error. Unmatched open parens/brackets." << std::endl;
    return 0;
  }

  std::cout << "The expression is balanced." << std::endl;
  return 0;
}
