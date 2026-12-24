/*
nosamisnotme
12/20/2026
SamGL
File: MathHelper.h
Description:
	Contains math functions for vectors and matrices.
*/
/*
Handedness: left
	+x:right
	+y:up
	+z:forward
Vectors:
	3D: Vec3(x,y,z) 3x1 matrix
	4D: Vec4(x,y,z,w) 4x1 matrix, w is 1 if vector should be treated as a point, 0 if vector is a direction
Matrix: 4x4
*/

#pragma once
#include<cmath>

constexpr double PI = 3.14159265358979323846;

inline double rad(double deg) {
	return deg * (PI / 180);
}

//3D vector struct
struct Vec3 {
	double x = 0;//+right,-left
	double y = 0;//+up,-down
	double z = 0;//+forward,-backwards

	Vec3() = default;
	Vec3(double x, double y, double z) : x(x), y(y), z(z) {};

	//define base operations
	Vec3 operator+(const Vec3& b) const { return Vec3(x + b.x, y + b.y, z + b.z); };
	Vec3 operator-(const Vec3& b) const { return Vec3(x - b.x, y - b.y, z - b.z); };
	Vec3 operator-() const { return Vec3(-x, -y, -z); };
	//handle scalar operations
	Vec3 operator*(double s) const { return Vec3(s * x, s * y, s * z); };
	Vec3 operator/(double s) const { return Vec3(x / s, y / s, z / s); };
};
//4D vector struct, 4th dimension 'w' represents whether to treat the other 3 dimensions as a point or direction
struct Vec4 { //w = 1, means x,y,z is a point; w = 0, means x,y,z is a direction
	double x = 0;
	double y = 0;
	double z = 0;
	double w = 1;

	Vec4() = default;
	Vec4(const Vec3& vec3, double w) : x(vec3.x), y(vec3.y), z(vec3.z), w(w) {};
	Vec4(double x, double y, double z, double w) : x(x), y(y), z(z), w(w) {};
};
//vector functions
inline double dot(const Vec3& a, const Vec3& b) {
	return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}
inline Vec3 cross(const Vec3& a, const Vec3& b) {
	return Vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline double length(const Vec3& a) {
	return sqrt(dot(a, a));
}
inline Vec3 normalize(const Vec3& a) {
	double len = length(a);
	//divide each axis by length to normalize
	if (len > 0) return a / len;
	else return Vec3();
}
inline Vec3 normalize(const Vec4& a) {
	double len = a.w;
	Vec3 t = Vec3(a.x / len, a.y / len, a.z / len);
	//divide each axis by length to normalize
	if (len > 0) return t;
	else return Vec3();
}


//4x4 Matrix
struct Mat4 {
	double m[4][4] = {};

	static Mat4 identity() {
		Mat4 mat;
		for (int i = 0; i < 4; i++) {
			mat.m[i][i] = 1;
		}
		return mat;
	}
	double* operator[](int i) { return m[i]; };
	const double* operator[](int i) const { return m[i]; };

	Mat4 operator*(const Mat4& t) const {
		Mat4 mat;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4; j++) {
				for (int k = 0; k < 4; k++) {
					mat[i][j] += m[i][k] * t[k][j];
				}
			}
		}
		return mat;
	}
	//handle 4x1 vector multiplied by 4x4 matrix
	Vec4 operator*(const Vec4& v) {
		Vec4 t = {};

		t.x = m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w;
		t.y = m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w;
		t.z = m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w;
		t.w = m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w;

		return t;
	}
};
//4x4 Matrix functions
inline Mat4 translationMatrix(double tx, double ty, double tz) {
	Mat4 t = Mat4().identity();
	t[0][3] = tx;
	t[1][3] = ty;
	t[2][3] = tz;
	return t;
}
inline Mat4 scaleMatrix(double sx, double sy, double sz) {
	Mat4 t = Mat4().identity();
	t[0][0] = sx;
	t[1][1] = sy;
	t[2][2] = sz;
	return t;
}
//Rotation functions:
//produces a 4x4 matrix that if you multiply a 4x1 vector by,
//will result in a 4x1 vector rotated about the axis the specified amount of radians
inline Mat4 rotateXMatrix(double radians) {
	double c = cos(radians);
	double s = sin(radians);

	Mat4 rot_x = Mat4().identity();
	rot_x[1][1] = c;
	rot_x[1][2] = -s;
	rot_x[2][1] = s;
	rot_x[2][2] = c;

	return rot_x;
}
inline Mat4 rotateYMatrix(double radians) {
	double c = cos(radians);
	double s = sin(radians);

	Mat4 rot_y = Mat4().identity();
	rot_y[0][0] = c;
	rot_y[2][0] = -s;
	rot_y[0][2] = s;
	rot_y[2][2] = c;

	return rot_y;
}
inline Mat4 rotateZMatrix(double radians) {
	double c = cos(radians);
	double s = sin(radians);

	Mat4 rot_z = Mat4().identity();
	rot_z[0][0] = c;
	rot_z[0][1] = -s;
	rot_z[1][0] = s;
	rot_z[1][1] = c;

	return rot_z;
}
//Calculate 4x4 perspective matrix
//needs camera FOV (radians), aspect ratio, near distance along z(closest distance to camera point is rendered), far distance along z(max view distance)
inline Mat4 perspectiveMatrix(double FOV, double aspect, double zn, double zf) {
	double f = (1 / tan(FOV / 2));

	Mat4 p = {};
	p[0][0] = f / aspect;
	p[1][1] = f;
	p[2][2] = zf / (zf - zn);
	p[2][3] = -(zn * zf) / (zf - zn);
	p[3][2] = 1;

	return p;
}