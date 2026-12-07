#include "utils.h"
#include <cmath>
Point3::Point3(double x, double y, double z) : x(x), y(y), z(z) {}

Point3 Point3::operator+(Point3& b) {
	return Point3(this->x + b.x, this->y + b.y, this->z + b.z);
}
Point3 Point3::operator-(Point3& b) {
	return Point3(this->x - b.x, this->y - b.y, this->z - b.z);
}
Point3 Point3::operator*(double s) {
	return Point3(this->x * s, this->y * s, this->z * s);
}

double abs(Point3& p) {
	return sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
}