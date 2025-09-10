#include <string>
#include "bmplib.h"

//Define your structs/classes in this file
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
        void init(uint32_t xdim, uint32_t ydim, ColorPixel background);
        void setPixel(ColorPixel p, uint32_t x, uint32_t y);
        void render(std::string filename);
            
    private:
        std::vector< std::vector<ColorPixel> > data;
};

class Drawing {
    public:
        Drawing();
        void parse(std::string filename);
        void draw();
        void write(std::string filename);
    private:
        ColorImage image;
        std::vector<Line> lines;
};
