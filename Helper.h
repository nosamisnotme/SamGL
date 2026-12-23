/*
nosamisnotme
12/20/2026
SamGL
File: Helper.h
Description:
	Includes other helper functions such as MathHelper. Also contains error codes.
*/

#pragma once
#include"MathHelper.h"

const enum error {
	WND_CREATE
};

struct screenPos {
	int x = 0;
	int y = 0;

	screenPos() = default;
	screenPos(int x, int y) : x(x), y(y) {};
};