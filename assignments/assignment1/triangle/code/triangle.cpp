//
//  triangle.cpp
//  triangle
//
//  Created by Andrew Goodney on 2/9/25.
//

#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

struct Point {
  double x;
  double y;
};

double calculateArea(const Point& p1, const Point& p2, const Point& p3) {
  return 0.5 * std::abs(p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) +
                        p3.x * (p1.y - p2.y));
}

int main(int argc, const char* argv[]) {
  std::string line;
  Point points[3];

  while (true) {
    std::cout
        << "Please enter 6 decimals for your triangle (or 'quit' to exit)\n"
        << "Inputs should be separated by whitespace: x1 y1 x2 y2 x3 y3\n>>> ";

    if (!std::getline(std::cin, line)) {
      // Input stream failed (e.g., EOF or Ctrl+C), break the loop
      std::cout << "\nInput stream ended. Goodbye!\n";
      break;
    }

    if (line == "quit") {
      std::cout << "Goodbye!\n";
      break;
    }

    std::istringstream ss(line);
    bool parseSuccess = true;

    for (int i = 0; i < 3 && parseSuccess; ++i) {
      if (!(ss >> points[i].x >> points[i].y)) {
        parseSuccess = false;
        break;
      }
    }

    if (!parseSuccess || ss.fail()) {
      std::cout << "Error: Invalid input. Please enter 6 numeric values.\n\n";

      // Clear any potential input stream errors
      if (std::cin.bad() || std::cin.eof()) {
        std::cout << "Input stream error detected. Exiting.\n";
        break;
      }
      std::cin.clear();

      continue;
    }

    double area = calculateArea(points[0], points[1], points[2]);
    std::cout << "Area: " << area << "\n\n";
  }

  return 0;
}
