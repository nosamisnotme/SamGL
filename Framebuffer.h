/*
nosamisnotme
12/20/2026
SamGL
File: Framebuffer.h
Description:
    
*/

#pragma once

#include <cstdint>
#include <vector>

class Framebuffer {
private:
    int width;
    int height;
    std::vector<uint32_t> pixels;

public:
    // constructor
    Framebuffer(int width, int height);

    // get framebuffer dimensions
    int getWidth() const;
    int getHeight() const;

    // set an individual pixel
    void setPixel(int x, int y, uint32_t color);

    // get an individual pixel
    uint32_t getPixel(int x, int y) const;

    // clear framebuffer
    void clear(uint32_t color);

    // get raw pixel data
    uint32_t* getData();
    const uint32_t* getData() const;
};