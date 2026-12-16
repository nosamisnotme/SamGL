#include "SamGL.h"

SamGL::SamGL(const int RES_WIDTH, const int RES_HEIGHT, const int SCALE, const char* TITLE, HINSTANCE hInstance, int nCmdShow) :
	RES_WIDTH(RES_WIDTH), RES_HEIGHT(RES_HEIGHT), SCALE(SCALE), TITLE(TITLE) {
	try {
		//initialize framebuffer then clear
		fb = new Framebuffer(CLIENT_WIDTH, CLIENT_HEIGHT);
		clear();

		//initialize window
		wnd = new Window(hInstance, RES_WIDTH, RES_HEIGHT);
		//window error handler
		if (!wnd->create(TITLE)) throw(error(WND_CREATE));
		//show window
		ShowWindow(wnd->getHandle(), nCmdShow);		
	}
	catch (const error& e) {
		//NEEDED  !!!!!!!!!!!  write crash log functionality
		exit(1);
	}
	catch (...) {
		exit(1);
	}
}

void SamGL::setPixel(const px& p) {
	//if ! isNormal(p) throw(PIXEL_OOB)
	
	//transform normalized to client resolution dimensions
	//denormalize(p);

	//initialize pixel in Framebuffer (round to closest whole client pixel position)
	px real_p = denormalize(p);
	int x = static_cast<int>(std::round(real_p.x));
	int y = static_cast<int>(std::round(real_p.y));
	if (x < 0 || x >= CLIENT_WIDTH || y < 0 || y >= CLIENT_HEIGHT) return;
	fb->setPixel(x,y,p.color);
}

//IMPORTANT!!!!!!!!!
//in graphics implementation this is what needs to be called each frame in a while(<SamGL>.update()) loop
bool SamGL::update() {
	if (wnd->processMessages()) {
		wnd->display(*fb);
		return true;
	}
	else return false;
}

//clear screen to COLOR
void SamGL::clear(uint32_t color) {
	fb->clear(color);
}
void SamGL::clear() {
	fb->clear(0);
}

//convert from 2d normalized position to real position, {x:[-1,1], y:[-1,1]} -> {x:[0,CLIENT_WIDTH], y:[0,CLIENT_HEIGHT]}
px SamGL::denormalize(const px& p) const {
	double real_x = (p.x + 1) * (static_cast<double>(CLIENT_WIDTH - 1) / 2);
	double real_y = (1 - p.y) * (static_cast<double>(CLIENT_HEIGHT - 1) / 2);
	return px(real_x, real_y, p.color);
}
//convert from 3d normalized position to 2d normalized position, {x:[-1,1], y:[-1,1], z:[-1,1]} -> {x:[-1,1], y:[-1,1]}
px SamGL::project(const np& p) {
	double proj_x = p.x / p.z / ASPECT;
	double proj_y = p.y / p.z / ASPECT;
	return px(proj_x, proj_y, p.color);
}

//project 3d point to x,y position on screen
void SamGL::setPoint(const np& p) {
	if (p.z <= 0) return;
	px norm_px = project(p);
	setPixel(norm_px);
}