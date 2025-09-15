#include <iostream>
#include <cmath>
#include <vector>

#include "bmplib.h"
#include "drawing.h"

using namespace std;

//implement your classes in this file

//adapted from https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm
std::vector<Point> plotLine(Point start, Point end)
{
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
	
	while(true)
	{
		Point p = {(double)x0, (double)y0};
		line.push_back(p);
		if (x0 == x1 && y0 == y1) break;
		int e2 = 2 * error;
		if(e2 >= dy) {
			error = error + dy;
			x0 = x0 + sx;
		}
		if(e2 <= dx) {
			error = error + dx;
			y0 = y0 + sy;
		}
	}
	return line;
}

//ColorImage contructor... do we need to do anything?
ColorImage::ColorImage() {} ;

//We give the init function for the ColorImage
void ColorImage::init(uint32_t xdim, uint32_t ydim, ColorPixel background)
{
    data.resize(ydim);
    for(size_t i = 0; i < ydim; i++)
    {
        data[i].resize(xdim);
    }
	//To do: set the background color
	
}

//And the render() implementation
void ColorImage::render(std::string filename)
{
    size_t ydim = data.size();
    size_t xdim = data[0].size();
    
    uint8_t*** image = new uint8_t**[ydim];
    for(size_t r = 0; r < ydim; r++)
    {
        image[r] = new uint8_t*[xdim];
        for(size_t c = 0; c < xdim; c++)
        {
            image[r][c] = new uint8_t[3];
        }
    }
    for(size_t r = 0; r < ydim; r++)
    {
        for(size_t c = 0; c < xdim; c++)
        {
            image[r][c][0] = (uint8_t)data[r][c].red;
            image[r][c][1] = (uint8_t)data[r][c].green;
            image[r][c][2] = (uint8_t)data[r][c].blue;
        }
    }
    writeRGBBMP(filename.c_str(), image, (int)ydim, (int)xdim);
}

//Implement ColorImage::setPixel() here


//Implement the Drawing class here
