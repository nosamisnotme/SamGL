#pragma once
#include"MathHelper.h"
#include<cstdint>
#include<utility>
#include<vector>

class Object {
protected:
	Vec3 position; //position in world space
	Vec3 rotation; //radians per second around x,y,z
	Vec3 scale = {1,1,1}; //scale factor
	uint32_t borderColor = 0x00ffffff;
	uint32_t fillColor = 0x00ffffff;

public:
	Object(double x, double y, double z) : position(x, y, z) {};

	//Use derived classes deconstructor instead of Objects
	virtual ~Object() = default;


	virtual const std::vector<Vec3>& getVertices() const = 0;
	virtual const std::vector <std::pair<int, int>>& getPairs() const = 0;


	//relative transformations
	void translate(double dx, double dy, double dz) {
		position = position + Vec3(dx,dy,dz);
	}
	void rotate(double dx, double dy, double dz) {
		rotation = rotation + Vec3(dx,dy,dz);
	}

	//setters
	void setPosition(double x, double y, double z) { position = Vec3(x, y, z); }
	//in radians
	void setOrientation(double x, double y, double z) { rotation = Vec3(x,y,z); }
	void setScale(double x, double y, double z) { scale = Vec3(x,y,z); }
	void setBorderColor(uint32_t color) { borderColor = color; }
	void setFillColor(uint32_t color) { fillColor = color; }

	//getters
	Vec3 getPosition() const { return position; }
	Vec3 getOrientation() const { return rotation; }
	Vec3 getScale() const { return scale; }
	uint32_t getBorderColor() const { return borderColor; }
	uint32_t getFillColor() const { return fillColor; }

	//scales objects vectors to specified size
	//rotates objects vectors
	//moves the objects model to where it is in world space
	Mat4 modelMatrix() const {
		return translationMatrix(position.x, position.y, position.z) *
			rotateZMatrix(rotation.z) *
			rotateYMatrix(rotation.y) *
			rotateXMatrix(rotation.x) *
			scaleMatrix(scale.x, scale.y, scale.z);
	}
};