#pragma once
#include <utility>
#include <string>
#include <vector>

typedef struct Point3 {
	double x;
	double y;
	double z;
	Point3(double x, double y, double z);
	Point3 operator+(Point3 b);
	Point3 operator-(Point3 b);
	Point3 operator*(double s);
} Point3;

double abs(const Point3& p);

Point3 operator+(const Point3& a, const Point3& b);
Point3 operator-(const Point3& a, const Point3& b);
Point3 operator*(const Point3& a, double s);
Point3 operator*(double s, const Point3& a);

typedef struct Triangle3 {
	Point3 a;
	Point3 b;
	Point3 c;
	Triangle3(Point3 a, Point3 b, Point3 c);
} Triangle3;

typedef struct TriangleInds {
	size_t a;
	size_t b;
	size_t c;
	TriangleInds(size_t a, size_t b, size_t c);
} TriangleInds;

std::string genLatexPoints(std::vector<Point3> points);
std::string genLatexEdges(std::vector<std::pair<Point3, Point3>> edges);
std::string genLatex2DInt(std::vector<std::pair<size_t, size_t>> pairs);