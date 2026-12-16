#include"Framebuffer.h"
#include<algorithm>

// constructor
Framebuffer::Framebuffer(int width, int height) {
	this->width = width;
	this->height = height;
	this->pixels = std::vector<uint32_t>(width * height, 0);
}

// get framebuffer dimensions
int Framebuffer::getWidth() const {
	return width;
}
int Framebuffer::getHeight() const {
	return height;
}
	
// set an individual pixel
void Framebuffer::setPixel(int x, int y, uint32_t color) {
	if ((x < 0) || (x >= width) || (y < 0) || (y >= height)) {
		return;
	}
	else {
		pixels[x + (static_cast<std::vector<uint32_t, std::allocator<uint32_t>>::size_type>(y) * width)] = color;
	}
}

// get an individual pixel
uint32_t Framebuffer::getPixel(int x, int y) const {
	if ((x < 0) || (x > width) || (y < 0) || (y > width)) {
		return 0;
	}
	else {
		return pixels[x + (static_cast<std::vector<uint32_t, std::allocator<uint32_t>>::size_type>(y) * width)];
	}
}

// clear framebuffer, DEFAULT = BLACK
void Framebuffer::clear(uint32_t color = 0) {
	for (int i = 0; i < width; i++) {
		for (int j = 0; j < height; j++) {
			setPixel(i, j, color);
		}
	}
}

// get raw pixel data
uint32_t* Framebuffer::getData() {
	return pixels.data();
}
const uint32_t* Framebuffer::getData() const {
	return pixels.data();
}