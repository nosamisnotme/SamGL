/*
nosamisnotme
12/20/2026
SamGL
File: SamGL.cpp
Description: 
	Contains the main graphics library base class functionality.
*/

#include "SamGL.h"

SamGL::SamGL(const int RES_WIDTH, const int RES_HEIGHT, const int SCALE, const char* TITLE, HINSTANCE hInstance, int nCmdShow) : 
RES_WIDTH(RES_WIDTH), RES_HEIGHT(RES_HEIGHT), SCALE(SCALE)
{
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

void SamGL::setPixel(double x_ndc, double y_ndc, uint32_t color) {
	screenPos p = toScreen(x_ndc, y_ndc);
	if ((p.x < 0) || (p.x >= CLIENT_WIDTH) || (p.y < 0) || (p.y >= CLIENT_HEIGHT)) return;
	fb->setPixel(p.x, p.y, color);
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

screenPos SamGL::toScreen(double x_ndc, double y_ndc) const {
	int x = static_cast<int>(round((x_ndc + 1) * (CLIENT_WIDTH - 1) / 2));
	int y = static_cast<int>(round((1 - y_ndc) * (CLIENT_HEIGHT - 1) / 2));
	return screenPos(x, y);
}

