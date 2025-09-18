#include "drawing.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

#include "bmplib.h"

using namespace std;

// implement your classes in this file

// adapted from https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm
std::vector<Point> plotLine(Point start, Point end) {
  int x0 = start.x;
  int y0 = start.y;
  int x1 = end.x;
  int y1 = end.y;

  int dx = abs(x1 - x0);
  int sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0);
  int sy = y0 < y1 ? 1 : -1;
  int error = dx + dy;

  std::vector<Point> line;

  while (true) {
    Point p = {(double)x0, (double)y0};
    line.push_back(p);
    if (x0 == x1 && y0 == y1)
      break;
    int e2 = 2 * error;
    if (e2 >= dy) {
      error = error + dy;
      x0 = x0 + sx;
    }
    if (e2 <= dx) {
      error = error + dx;
      y0 = y0 + sy;
    }
  }
  return line;
}

// ColorImage contructor... do we need to do anything?
ColorImage::ColorImage() {};

// We give the init function for the ColorImage
void ColorImage::init(uint32_t xdim, uint32_t ydim,
                      const ColorPixel &background) {
  data.resize(ydim);
  for (size_t i = 0; i < ydim; i++) {
    data[i].resize(xdim, background);
  }
}

// And the render() implementation
void ColorImage::render(const std::string &filename) const {
  size_t ydim = data.size();
  size_t xdim = data[0].size();

  uint8_t ***image = new uint8_t **[ydim];
  for (size_t r = 0; r < ydim; r++) {
    image[r] = new uint8_t *[xdim];
    for (size_t c = 0; c < xdim; c++) {
      image[r][c] = new uint8_t[3];
    }
  }
  for (size_t r = 0; r < ydim; r++) {
    for (size_t c = 0; c < xdim; c++) {
      image[r][c][0] = (uint8_t)data[r][c].red;
      image[r][c][1] = (uint8_t)data[r][c].green;
      image[r][c][2] = (uint8_t)data[r][c].blue;
    }
  }
  writeRGBBMP(filename.c_str(), image, (int)ydim, (int)xdim);
}

// Implement ColorImage::setPixel() here
bool ColorImage::setPixel(const ColorPixel &p, uint32_t x, uint32_t y) {
  if (data.empty() || y < 0 || x < 0 || y >= data.size() ||
      x >= data[0].size()) {
    return false;
  }
  data[y][x] = p;
  return true;
}

// Implement the Drawing class here
Drawing::Drawing() {}

bool Drawing::parse(const std::string &filename) {
  // Open and check file
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << std::endl;
    return false;
  }

  // Read image dimensions (first line)
  uint32_t xdim, ydim;
  file >> xdim >> ydim;

  // Read background color (second line)
  ColorPixel background;
  file >> background.red >> background.green >> background.blue;

  // Read number of lines (third line)
  int numLines;
  file >> numLines;

  if (file.fail()) {
    std::cerr << "Error: Invalid file format in " << filename << std::endl;
    return false;
  }

  // Initialize the image
  image.init(xdim, ydim, background);

  // Read the specified number of lines
  for (int i = 0; i < numLines; i++) {
    Line line;
    file >> line.start.x >> line.start.y >> line.end.x >> line.end.y >>
        line.c.red >> line.c.green >> line.c.blue;

    if (file.fail()) {
      std::cerr << "Error: Could not read line " << (i + 1) << std::endl;
      return false;
    }
    lines.push_back(line);
  }

  // Close the file
  file.close();
  return true;
}

// Draw lines onto the image
void Drawing::draw() {
  for (const Line &line : lines) {
    std::vector<Point> points = plotLine(line.start, line.end);
    for (const Point &p : points) {
      image.setPixel(line.c, static_cast<uint32_t>(round(p.x)),
                     static_cast<uint32_t>(round(p.y)));
    }
  }
}

// Write the image to a file
void Drawing::write(const std::string &filename) const {
  image.render(filename);
}