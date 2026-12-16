#pragma once

#include<windows.h>
#include<cmath>
#include"Framebuffer.h"
#include"Window.h"
#include"Helper.h"


class SamGL {
private:
	//native resolution
	const int RES_WIDTH;
	const int RES_HEIGHT;
	//How much client resolution is scaled down compared to native resolution.
	const int SCALE;
	const char* TITLE;
	//client scaled resolution
	const int CLIENT_WIDTH = RES_WIDTH / SCALE;
	const int CLIENT_HEIGHT = RES_HEIGHT / SCALE;
	const double ASPECT = static_cast<double>(CLIENT_WIDTH) / CLIENT_HEIGHT;

	Framebuffer* fb = nullptr;
	Window* wnd = nullptr;

public:
	//create new graphical window, needs resolution, scale and application title.
	SamGL(const int RES_WIDTH, const int RES_HEIGHT, const int SCALE, const char* TITLE, 
		//pass directly from main
		HINSTANCE hInstance,
		int nCmdShow);

	void setPixel(const px& p);
	void setPoint(const np& p);
	bool update();
	void clear(uint32_t color);
	void clear();//default color = black
protected:
	px denormalize(const px& p) const;
	//convert from (x,y)-normalized 3d position to real 2d position, {x:[-1,1], y:[-1,1], z:(-inf,inf)} -> {x:[0,CLIENT_WIDTH], y:[0,CLIENT_HEIGHT]}
	px project(const np& p);
};