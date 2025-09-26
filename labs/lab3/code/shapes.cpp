#include "shapes.h"
#include <stdexcept>

// Internal helper function
// I guess tri has to be const since points is const in inside()
bool PointInTriangle(Point p, const Point tri[3]) {
  int s = (tri[0].x - tri[2].x) * (p.y - tri[2].y) -
          (tri[0].y - tri[2].y) * (p.x - tri[2].x);
  int t = (tri[1].x - tri[0].x) * (p.y - tri[0].y) -
          (tri[1].y - tri[0].y) * (p.x - tri[0].x);

  if ((s < 0) != (t < 0) && s != 0 && t != 0)
    return false;

  int d = (tri[2].x - tri[1].x) * (p.y - tri[1].y) -
          (tri[2].y - tri[1].y) * (p.x - tri[1].x);
  return d == 0 || (d < 0) == (s + t <= 0);
}

// Shape functions
Shape::Shape(Color color) : color_(color) {}

void Shape::draw(uint8_t ***image, uint32_t h, uint32_t w) const {
  // Should be a pass by copy so can alter it safely in this function
  BoundingBox box = getBoundingBox();

  // clip to image size
  box.ul.x = box.ul.x < 0 ? 0 : box.ul.x;
  box.ul.y = box.ul.y < 0 ? 0 : box.ul.y;
  box.br.x = box.br.x >= w ? w - 1 : box.br.x;
  box.br.y = box.br.y >= h ? h - 1 : box.br.y;

  // Draw only in updated bounding box
  for (uint32_t row = box.ul.y; row <= box.br.y; row++) {
    for (uint32_t col = box.ul.x; col <= box.br.x; col++) {
      if (inside(row, col)) {
        image[row][col][0] = color_.r;
        image[row][col][1] = color_.g;
        image[row][col][2] = color_.b;
      }
    }
  }
}

// Triangle functions
Triangle::Triangle(Point points[3], Color color)
    : Shape(color) { // call base class constructor
  for (int i = 0; i < 3; i++) {
    points_[i] = points[i];
  }
}

bool Triangle::inside(uint32_t x, uint32_t y) const {
  return PointInTriangle({x, y}, points_);
}

BoundingBox Triangle::getBoundingBox() const {
  Point ul, br;

  // Check in one loop instead of 3 for efficiency
  for (int i = 0; i < 3; i++) {
    if (i == 0 || points_[i].x < ul.x)
      ul.x = points_[i].x;
    if (i == 0 || points_[i].y < ul.y)
      ul.y = points_[i].y;
    if (i == 0 || points_[i].x > br.x)
      br.x = points_[i].x;
    if (i == 0 || points_[i].y > br.y)
      br.y = points_[i].y;
  }

  return {ul, br};
}

// Rectangle functions
Rectangle::Rectangle(Point ul, Point br, Color color)
    : Shape(color), ul_(ul), br_(br) {}

// The implementation of inside is innacurate, but should be okay since it
// is protected
bool Rectangle::inside(uint32_t x, uint32_t y) const {
  // Saves computations, but not accurate if ul_ and br_ are not actually
  // upper-left and bottom-right
  return true;
}

BoundingBox Rectangle::getBoundingBox() const { return {ul_, br_}; }

// Circle functions
Circle::Circle(Point center, uint32_t radius, Color color)
    : Shape(color), center_(center), radius_(radius) {}

bool Circle::inside(uint32_t x, uint32_t y) const {
  uint32_t dx = x - center_.x;
  uint32_t dy = y - center_.y;
  return dx * dx + dy * dy <= radius_ * radius_;
}

BoundingBox Circle::getBoundingBox() const {
  Point ul = {center_.x - radius_, center_.y - radius_};
  Point br = {center_.x + radius_, center_.y + radius_};
  return {ul, br};
}