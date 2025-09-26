#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

#include "bmplib.h"
#include "shapes.h"

// Dynamically allocates a 3D array for the image.
uint8_t ***NewImage(uint8_t background[3], int32_t h, int32_t w) {
  uint8_t ***img = new uint8_t **[h];
  for (int r = 0; r < h; ++r) {
    img[r] = new uint8_t *[w];
    for (int c = 0; c < w; ++c) {
      img[r][c] = new uint8_t[3];
      img[r][c][0] = background[0];
      img[r][c][1] = background[1];
      img[r][c][2] = background[2];
    }
  }
  return img;
}

// Deallocates the memory for a 3D image array.
void DeleteImage(uint8_t ***image, int32_t h, int32_t w) {
  if (!image)
    return;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      delete[] image[r][c];
    }
    delete[] image[r];
  }
  delete[] image;
}

int main(int argc, char *argv[]) {
  if (argc > 2) {
    std::cout << "Usage: " << argv[0] << " [outputfile]" << std::endl;
    return 1;
  }

  // Hardcoded but should be fine for this lab
  constexpr int32_t kImageHeight = 1024;
  constexpr int32_t kImageWidth = 1024;

  // Make the background white
  uint8_t bg[] = {255, 255, 255};
  uint8_t ***image = NewImage(bg, kImageHeight, kImageWidth);

  // User input loop
  std::string input;
  while (input != "quit") {
    // Get shape type
    std::cout
        << "Enter shape to draw (triangle, rectangle, circle) or 'quit': ";
    std::cin >> input;

    // Convert input to lowercase for easier comparison
    std::transform(input.begin(), input.end(), input.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    // Triangle logic
    if (input == "triangle") {
      Point points[3];
      Color color;
      std::cout
          << "Enter 3 points (x y) and color (r g b) separated by spaces: ";
      std::cin >> points[0].x >> points[0].y >> points[1].x >> points[1].y >>
          points[2].x >> points[2].y >> color.r >> color.g >> color.b;

      // Check for invalid input
      if (std::cin.fail()) {
        std::cin.clear();
        std::cout << "Invalid input. Please enter numeric values." << std::endl;
        continue;
      }

      // Create and draw the triangle
      Triangle tri(points, color);
      tri.draw(image, kImageHeight, kImageWidth);

      // Triangle should be destroyed automatically when going out of scope

      // Rectangle logic
    } else if (input == "rectangle") {
      Point p1, p2;
      Color color;
      std::cout << "Enter two opposite corners (x y) and color (r g b): ";
      std::cin >> p1.x >> p1.y >> p2.x >> p2.y >> color.r >> color.g >> color.b;

      // Check for invalid input
      if (std::cin.fail()) {
        std::cin.clear();
        std::cout << "Invalid input. Please enter numeric values." << std::endl;
        continue;
      }

      // Create and draw the rectangle
      Rectangle rect(p1, p2, color);
      rect.draw(image, kImageHeight, kImageWidth);

      // Rectangle should be destroyed automatically when going out of scope

      // Circle logic
    } else if (input == "circle") {
      Point center;
      int32_t radius;
      Color color;
      std::cout << "Enter center (x y), radius, and color (r g b): ";
      std::cin >> center.x >> center.y >> radius >> color.r >> color.g >>
          color.b;

      // Check for invalid input
      if (std::cin.fail()) {
        std::cin.clear();
        std::cout << "Invalid input. Please enter numeric values." << std::endl;
        continue;
      }

      // Create and draw the circle
      Circle circ(center, radius, color);
      circ.draw(image, kImageHeight, kImageWidth);

      // Circle should be destroyed automatically when going out of scope

      // Invalid shape input
    } else if (input != "quit") {
      std::cout << "Unknown shape: " << input << '\n';
    }
  }

  // Write image and clean up
  const char *outfile = (argc > 1) ? argv[1] : "output.bmp";
  writeRGBBMP(outfile, image, kImageHeight, kImageWidth);
  DeleteImage(image, kImageHeight, kImageWidth);
  return 0;
}