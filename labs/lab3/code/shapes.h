// Technically not best practice, but I like pragma once for header guards
// over macros like #ifndef SHAPES_H
#pragma once
#include <cstdint>
#include <vector>

// Personal preference (and best practice) is to avoid "using namespace" in
// using namespace std;

// Structs ---
struct Color {
  uint8_t r, g, b;
};
struct Point {
  uint32_t x, y;
};
struct BoundingBox {
  Point ul, br;
};

// This should be an internal function (not exposed to other files)
// So commented out of header
// bool PointInTriangle(Point p, Point tri[3]);

// Base Class ---
class Shape {
 public:
  Shape(Color color);

  // Make functions const since they don't modify the object
  void draw(uint8_t*** image, uint32_t h, uint32_t w) const;

 protected:
  // Make these pure virtual since they should only be called through draw()
  virtual bool inside(uint32_t x, uint32_t y) const = 0;
  virtual BoundingBox getBoundingBox() const = 0;

 private:
  // Use underscore suffix for member variables, not m_ prefix
  Color color_;
};

// Triangle, Rectangle, Circle classes ---
class Triangle : public Shape {
 public:
  Triangle(Point points[3], Color color);

 protected:
  bool inside(uint32_t x, uint32_t y) const override;
  BoundingBox getBoundingBox() const override;

 private:
  Point points_[3];
};

class Rectangle : public Shape {
 public:
  Rectangle(Point ul, Point br, Color color);

 protected:
  // The implementation of inside is innacurate, but should be okay since it
  // is protected
  bool inside(uint32_t x, uint32_t y) const override;
  BoundingBox getBoundingBox() const override;

 private:
  Point ul_, br_;
};

class Circle : public Shape {
 public:
  Circle(Point center, uint32_t radius, Color color);

 protected:
  bool inside(uint32_t x, uint32_t y) const override;
  BoundingBox getBoundingBox() const override;

 private:
  Point center_;
  uint32_t radius_;
};
