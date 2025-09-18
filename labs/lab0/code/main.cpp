//
//  main.cpp
//  lab0
//
//  Add your information here
//  Arvin Duh
//  09/17/2025
#pragma once
#include <iostream>
#include <string>

using std::string;

int main(int argc, const char *argv[]) {
  // Local var
  string name;
  int num;

  // IO
  std::cout << "Hi! Welcome to CSCI 114! What is your name?\n>>> ";
  std::cin >> name;
  std::cout << "\nOk great! What is your favorite number?\n>>> ";
  std::cin >> num;
  std::cout << "\nGreat to meet you " << name << "! Your favorite number is "
            << num << "! That's awesome.";
}
