#pragma once

const enum error {
	WND_CREATE
};
struct px { //position + color
	double x;
	double y;
	uint32_t color;
};
struct np { //position is normalized in 3d space on x/y axis, z is unbounded as camera is parallel to z axis
	double x;
	double y;
	double z;
	uint32_t color;
};
struct camera {//degree offset from axis in radians
	double theta_x = 0;
	double theta_y = 0;
	double theta_z = 0;
};