#pragma once
#include <cmath>
#include <vector>
#include <utility>
#include "utils.h"


class PointSphere {
public:
	PointSphere(double radius, int subdivisions);
	Point3 getCoordinate(size_t ind);
	double getConcA(size_t ind);
	double getConcB(size_t ind);
	double getLaplacian(size_t ind);
	void diffuse(double dt, double D_a, double D_b);
private:
	std::vector<Point3> coordinates;
	std::vector<double> conc_a;
	std::vector<double> conc_b;
	std::vector<std::pair<size_t, size_t>> edges;
	std::vector<double> edgeWeights;
};