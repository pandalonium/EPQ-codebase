#include "utils.h"
#include <cmath>
#include <format>

Point3::Point3(double x, double y, double z) : x(x), y(y), z(z) {};

Point3 Point3::operator+(Point3 b) {
	return Point3(this->x + b.x, this->y + b.y, this->z + b.z);
}
Point3 Point3::operator-(Point3 b) {
	return Point3(this->x - b.x, this->y - b.y, this->z - b.z);
}
Point3 Point3::operator*(double s) {
	return Point3(this->x * s, this->y * s, this->z * s);
}

double abs(Point3& p) {
	return sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
}

Triangle3::Triangle3(Point3 a, Point3 b, Point3 c) : a(a), b(b), c(c) {};
TriangleInds::TriangleInds(size_t a, size_t b, size_t c) : a(a), b(b), c(c) {};

std::string genLatex3D(std::vector<Point3> points) {
	std::string output = "\\left[";
	for (const Point3& pt : points) {
		output += std::format("\\left({0:.3f},{1:.3f},{2:.3f}\\right),", pt.x, pt.y, pt.z);
	}
	output.pop_back();
	output += "\\right]";
	return output;
}