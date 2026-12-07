#pragma once
#include <utility>

typedef struct Point3 {
	double x;
	double y;
	double z;
	Point3(double x, double y, double z);
	Point3 operator+(Point3& b);
	Point3 operator-(Point3& b);
	Point3 operator*(double s);
} Point3;

double abs(Point3& p);