#pragma once
#include <cmath>
#include <vector>
#include <utility>
#include "utils.h"


class PointSphere {
public:
	
	PointSphere(double radius, int subdivisions);
	const Point3& getCoordinate(size_t ind);
	const size_t getNPoints();
	const std::pair<size_t, size_t>& getEdge(size_t ind);
	const size_t getNEdges();
	double getConcA(size_t ind);
	double getConcB(size_t ind);
private:
	std::vector<Point3> mCoordinates;
	size_t mNPoints;
	std::vector<double> mConc_a;
	std::vector<double> mConc_b;
	std::vector<std::pair<size_t, size_t>> mEdges;
	std::vector<double> mEdgeWeights;
};