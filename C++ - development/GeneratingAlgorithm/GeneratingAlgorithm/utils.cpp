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

Point3 operator+(const Point3& a, const Point3& b) {
	return Point3(a.x + b.x, a.y + b.y, a.z + b.z);
}
Point3 operator-(const Point3& a, const Point3& b) {
	return Point3(a.x - b.x, a.y - b.y, a.z - b.z);
}
Point3 operator*(const Point3& a, double s) {
	return Point3(a.x * s, a.y * s, a.z * s);
}
Point3 operator*(double s, const Point3& a) {
	return Point3(a.x * s, a.y * s, a.z * s);
}

double abs(const Point3& p) {
	return sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
}

Triangle3::Triangle3(Point3 a, Point3 b, Point3 c) : a(a), b(b), c(c) {};
TriangleInds::TriangleInds(size_t a, size_t b, size_t c) : a(a), b(b), c(c) {};

std::string genLatexPoints(std::vector<Point3> points) {
	std::string output = "\\left[";
	for (const Point3& pt : points) {
		output += std::format("\\left({0:.4f},{1:.4f},{2:.4f}\\right),", pt.x, pt.y, pt.z);
	}
	output.pop_back();
	output += "\\right]";
	return output;
}

std::string genLatexEdges(std::vector<std::pair<Point3, Point3>> edges) {
	std::string output = "\\left[";
	for (const auto& [pt1,pt2] : edges) {
		output += std::format("\\begin{{bmatrix}}{0:.4f}&{1:.4f}&{2:.4f}\\\\{3:.4f}&{4:.4f}&{5:.4f}\\end{{bmatrix}},", pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z);
	}
	output.pop_back();
	output += "\\right]";
	return output;
}
std::string genLatex2DInt(std::vector<std::pair<size_t, size_t>> pairs) {
	std::string output = "\\left[";
	for (const auto& [ind1, ind2] : pairs) {
		output += std::format("\\left({0},{1}\\right),", ind1, ind2);
	}
	output.pop_back();
	output += "\\right]";
	return output;
}