/*
nosamisnotme
12/20/2026
SamGL
File: SamGL.h
Description: 
	The main graphics header file
*/

#pragma once

#include<windows.h>
#include<cmath>
#include"Framebuffer.h"
#include"Window.h"
#include"Helper.h"
#include"Object.h"
#include"Cube.h"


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

	screenPos toScreen(double x_ndc, double y_ndc) const;

public:
	//create new graphical window, needs resolution, scale and application title.
	SamGL(const int RES_WIDTH, const int RES_HEIGHT, const int SCALE, const char* TITLE,
		//pass directly from main
		HINSTANCE hInstance, int nCmdShow);

	void setPixel(double x_ndc, double y_ndc, uint32_t color);
	bool update();
	void clear(uint32_t color);
	void clear();//default color = black
	void drawLine(double x0_ndc, double y0_ndc, double x1_ndc, double y1_ndc, uint32_t color);
	void draw(const Object& o, const Mat4& view, const Mat4& proj);
};