//
//  main.cpp
//  lab2
//
//  Created by Andrew Goodney on 1/26/25.
//

#pragma once
#include "bmplib.h"
#include "drawing.h"
#include <iostream>

int main(int argc, const char *argv[]) {
  // Check for 1 or 2 arguments (input file required, output file optional)
  if (argc < 2 || argc > 3) {
    std::cerr << "Usage: ./lab2 <input_file> [output_file]" << std::endl;
    return 1;
  }

  // Set default output filename or use provided one
  std::string outputFile = (argc == 3) ? argv[2] : "output.bmp";

  Drawing drawing;

  if (!drawing.parse(argv[1])) {
    std::cerr << "Error: Failed to parse input file." << std::endl;
    return 1;
  }

  drawing.draw();
  drawing.write(outputFile);

  return 0;
}
