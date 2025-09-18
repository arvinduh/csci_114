#pragma once
#include "bmplib.h"
#include <string>
#include <vector>

// Define your structs/classes in this file
struct ColorPixel {
  uint32_t red, green, blue;
};

struct Point {
  double x, y;
};

struct Line {
  Point start, end;
  ColorPixel c;
};

class ColorImage {
public:
  ColorImage();
  void init(uint32_t xdim, uint32_t ydim, const ColorPixel &background);
  bool setPixel(const ColorPixel &p, uint32_t x, uint32_t y);
  void render(const std::string &filename) const;

private:
  std::vector<std::vector<ColorPixel>> data;
};

class Drawing {
public:
  Drawing();
  bool parse(const std::string &filename);
  void draw();
  void write(const std::string &filename) const;

private:
  ColorImage image;
  std::vector<Line> lines;
};
