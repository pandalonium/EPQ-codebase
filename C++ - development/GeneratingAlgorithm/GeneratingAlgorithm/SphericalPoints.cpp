#include "SphericalPoints.h"

inline std::vector<std::vector<Point3>> subdivideFace(Triangle3 tri, unsigned int n) {
	std::vector<std::vector<Point3>> output;
	double n_rcpl = 1.0 / n;
	output.push_back({ tri.a });
	for (size_t i = 1; i <= n; i++) {
		double t = n_rcpl * i;
		Point3 start = tri.a * (1 - t) + tri.b * t;
		Point3 end = tri.a * (1 - t) + tri.c * t;
		double i_rcpl = 1.0 / i;
		std::vector<Point3> row;
		row.reserve(i + 1);
		for (size_t j = 0; j <= i; j++) {
			double s = i_rcpl * j;
			row.push_back(start * (1 - s) + end * s);
		}
		output.push_back(row);
	};
	return output;
}

PointSphere::PointSphere(double radius, int subdivisions) {
	const std::vector<Point3> ICO_VERTICES = {
		{0, -0.5, -0.8090169943749475 },
		{0, 0.5, -0.8090169943749475  },
		{0, -0.5, 0.8090169943749475  },
		{0, 0.5, 0.8090169943749475	  },
		{-0.8090169943749475, 0, -0.5 },
		{-0.8090169943749475, 0, 0.5  },
		{0.8090169943749475, 0, -0.5  },
		{0.8090169943749475, 0, 0.5	  },
		{-0.5, -0.8090169943749475, 0 },
		{0.5, -0.8090169943749475, 0  },
		{-0.5, 0.8090169943749475, 0  },
		{0.5, 0.8090169943749475, 0   }
	};

	const std::vector<TriangleInds> ICO_FACES = {
		{0, 1, 4},
		{0, 1, 6},
		{0, 4, 8},
		{0, 6, 9},
		{0, 8, 9},
		{1, 4, 10},
		{1, 6, 11},
		{1, 10, 11},
		{2, 3, 5},
		{2, 3, 7},
		{2, 5, 8},
		{2, 7, 9},
		{2, 8, 9},
		{3, 5, 10},
		{3, 7, 11},
		{3, 10, 11},
		{4, 5, 8},
		{4, 5, 10},
		{6, 7, 9},
		{6, 7, 11}
	};
	this->mNPoints = 10 * (subdivisions + 1) * (subdivisions + 2);
	this->mCoordinates.reserve(this->mNPoints);
	for (const TriangleInds& triangle : ICO_FACES) {
		auto subdivided = subdivideFace({ ICO_VERTICES.at(triangle.a),ICO_VERTICES.at(triangle.b),ICO_VERTICES.at(triangle.c)},subdivisions);
		for (auto row : subdivided) {
			for (auto point : row) {
				this->mCoordinates.push_back(point * (1 / abs(point)));
			}
		}
	}
}; // TODO

Point3 PointSphere::getCoordinate(size_t ind) { return this->mCoordinates.at(ind); }; // TODO
const size_t PointSphere::getNPoints() { return this->mNPoints; };
double PointSphere::getConcA(size_t ind) { return 0; }; // TODO
double PointSphere::getConcB(size_t ind) { return 0; }; // TODO
