## CSCI 114 Lab 3: Shape Drawing

For this lab we are going to write an interactive shape drawing program that will help us practice with inheritance.

Inheritance in C++ lets us create a heirarchy of object types that are related. Shared or common code is put higher up the heirarchy and objects are specialized as needed to implement functionality unique to the object type.

For this lab we will use a two-level heirarchy of Shapes. We will implement Trianges, Rectangles and Circles all as derived (or child) classes from a base (or parent) class `Shape`. `Shape` will contain code common to all Shapes, while the derived classes will implement functionaly specific to their shape.

#### DerivedData

If you're on macOS, make sure to update your derived data directory like previous labs.

#### Your Task

You will implement an interactive program that will draw filled in shapes in a 1024x1024 sized image. The skeleton code allowcates a blank image for you.

Your program will ask the user to enter which shape they want to draw. Then given the shape type, your program will collect the inputs required to instantiate the shape, e.g for a circle you would collect the center (x, y), the radius, and the fill color.

Once you have the required data, your program will instantiate an object of the correct type and use the object to draw the shape into the image.

After drawing, ask the user if they want to draw another shape. If the user enters "quit", quit the program and output the image (the output code is given).

### The objects

```C++
struct Color {
	uint8_t r, g, b;
};

struct Point {
	uint32_t x, y;
};

struct BoundingBox {
	Point ul, br;
};

class Shape {
public:
	Shape(Color c);
	void draw(uint8_t*** image, uint32_t h, uint32_t w);
	virtual bool inside(uint32_t x, uint32_t y) = 0;
	virtual BoundingBox getBoundingBox() = 0;
private:
	Color m_color;
};
```

Here we can see the interface for the `Shape` class. This class is a `virtual` class, meaning it is incomplete and can not be instantiated. Your job is to use the class as the base for the other classes. 

But we can see some common code: the `Shape()` constructor takes a color. This makes sense because all shapes have a color, which is stored as the `Color m_color` data member.

The drawing algorithm is based on tracing over the "bounding box" for the given shape and deciding if the current pixel is "inside" or "outside" the shape. Thus, we can have a common `draw()` method, but we need shape-specific `inside()` and `getBoundingBox()` methods.

When implementing the `draw()` method, if you encounter `x,y` pixel locations that are out-of-bounds, you should ignore them.

##### The Triangle
```
class Triangle : public Shape {
public:
	//What data does the constructor need?
	Triangle(/* ?? */);
	bool inside(uint32_t x, uint32_t y); //we'll give you this code
	BoundingBox getBoundingBox(); //how do you get the bounding box for a triangle?
private:
	//what data structures do we need to describe a triangle?
};
```
The `Triangle` definition is partially done for you. Follow the comments to implement the triangle. After the triangle is implemented, you should be able to complete `main.cpp` enough to draw triangles in your image.

Now implement the `Circle` and `Rectangle` classes following the pattern in `Triangle`. What data do you need to model a `Circle` or a `Rectangle`? How do you determine the bounding box and how do you determine if a given `x,y` location is "inside" the shape?

#### Hints

- For the `Shape` object you only need to implement two methods: the constructor and the `Shape::draw()`method. The constructor only needs to set the `m_color` data member. The `draw()` class is more interesting. Your code should call `getBoundingBox()` to get the region over which you iterate in order to draw the shape. Then you will iterate over all `x,y` coordinates inside the bounding box, and test to see if that location is inside the shape. If it is, then you color the pixel given the `m_color` data member.

- For each derived shape, you'll need to have one of the inputs to the constructor be the shape's color, however since that data member is `private` on the `Shape` class, you'll need to use the "constructor initialization list" syntax to pass that color to the shape constructor.

- For each derived shape you only need to implement three methods:

  - The constructor: given the shape, what data do you need to represent it? These should be the inputs to the constructor, along with the color.
  - `inside(uint32_t x, uint32_t y)` given `x` and `y` coordinates and the information you collected about the shape, is this location inside the shape?
  - `getBoundingBox()` for the given shape what is the cooridnates of the upper-left and lower-right "bounding box" (a rectangle) that surrounds the shape. This of course depends on the data members for a particular shape.

- For each derived shape you also need to decide on a set of private data members to add. Think about what data is needed to represent a circle, a rectangle, etc.

- To set a particular pixel inside draw you can do:
  ```
  image[y][x][0] = m_color.red;
  image[y][x][1] = m_color.green;
  image[y][x][2] = m_color.blue;
  ```
  

  
