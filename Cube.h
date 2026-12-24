#pragma once
#include"Object.h"

class Cube : public Object {
public:
	Cube(double x, double y, double z, double scale = 1) : Object(x,y,z) {
		setScale(scale,scale,scale);
	}

	const std::vector<Vec3>& getVertices() const override {
		static const std::vector<Vec3> v = {
			Vec3(0.5,0.5,0.5), Vec3(-0.5,0.5,0.5), Vec3(-0.5,-0.5,0.5), Vec3(0.5,-0.5,0.5),//Cube back face(+z is away from camera)
			Vec3(0.5,0.5,-0.5), Vec3(-0.5,0.5,-0.5), Vec3(-0.5,-0.5,-0.5), Vec3(0.5,-0.5,-0.5)//front face
		};
		return v;
	}
	const std::vector <std::pair<int, int>>& getPairs() const override {
		static const std::vector<std::pair<int, int>> v = {
			{0,1},{1,2},{2,3},{3,0}, //back face
			{4,5},{5,6},{6,7},{7,4}, //front face
			{0,4},{1,5},{2,6},{3,7} //connecting faces
		};
		return v;
	}
};