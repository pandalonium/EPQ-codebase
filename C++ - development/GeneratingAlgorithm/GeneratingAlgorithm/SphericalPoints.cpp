#include "SphericalPoints.h"

inline std::vector<std::vector<Point3>> subdivideFace(Triangle3 tri, unsigned int n) {
	std::vector<std::vector<Point3>> output;
	double n_rcpl = 1.0 / n;
	for (size_t i = n; i > 0; i--) {
		double t = n_rcpl * i;
		Point3 start = tri.a * (1 - t) + tri.b * t;
		Point3 end = tri.a * (1 - t) + tri.c * t;
		double i_rcpl = 1.0 / i;
		std::vector<Point3> row;
		row.reserve(i + 1);
		for (size_t j = 0; j <= i; j++) {
			double s = i_rcpl * j;
			Point3 point = start * (1 - s) + end * s;
			row.push_back(point * (1/abs(point)));
		}
		output.push_back(row);
	};
	output.push_back({ tri.a });
	return output;
}

inline std::vector<Point3> subTriangle(std::vector<std::vector<Point3>> lattice, int latticeSize, int subSize) {
	std::vector<Point3> output;
	int base = (latticeSize / 3) - (subSize / 3);

	// First edge
	for (size_t i = 0;i <= subSize; i++) {
		output.push_back(lattice.at(base + i).at(base));
	}
	// Second edge
	for (size_t i = 1; i <= subSize; i++) {
		output.push_back(lattice.at(base + subSize - i).at(base + i));
	}
	// Third edge
	for (size_t i = 1; i < subSize; i++) {
		output.push_back(lattice.at(base).at(base + subSize - i));
	}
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
	std::vector<std::vector<std::vector<Point3>>> subdividedFaces;
	std::vector<size_t> lastLayerInds;
	std::vector<std::vector<Point3>> outerLayers;
	subdividedFaces.reserve(20);
	for (const TriangleInds& triangle : ICO_FACES) {
		// Index of point j of layer i and subdivisions n with start ind s:
		// x = (n % 3) + 3*i
		// s + x*(x+1) / 2 + j
		size_t startInd = this->mCoordinates.size();
		auto subdivided = subdivideFace({ ICO_VERTICES.at(triangle.a),ICO_VERTICES.at(triangle.b),ICO_VERTICES.at(triangle.c)},subdivisions);
		std::vector<std::vector<Point3>> layers;
		layers.reserve(subdivisions / 3 + 1);
		// Work from the middle of a face outwards
		for (int i = subdivisions % 3;i <= subdivisions;i += 3) {
			std::vector<Point3> layer = subTriangle(subdivided, subdivisions, i);
			layers.push_back(layer);
		}
		size_t layerInd = startInd;
		for (int i = 0; i < layers.size() - 1; i++) {
			size_t layerWidth = (subdivisions % 3) + 3 * i;
			size_t layerSize = (layerWidth == 0) ? 1 : 3 * layerWidth;
			for (int j = 0; j < layerSize; j++) {
				this->mCoordinates.push_back(layers.at(i).at(j));
				// Build edges
				this->mEdges.push_back({ layerInd + j, layerInd + ((j + 1) % layerSize) });
				if (j % (layerSize / 3) == 1) {
					this->mEdges.push_back({ layerInd + j, layerInd + ((j - 2 + layerSize) % layerSize) });
				}
				if (i == layers.size() - 2) { continue; }
				if (j == 0) {
					this->mEdges.push_back({ layerInd + j, layerInd + 2*layerSize + j + 7 });
					this->mEdges.push_back({ layerInd + j, layerInd + 2*layerSize + j + 8 });
				}
				if (0 <= j and j <= layerSize / 3) {
					this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 1 });
					this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 2 });
				}
				if (layerSize / 3 <= j and j <= 2 * (layerSize / 3)) {
					this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 4 });
					this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 5 });
				}
				if (2* (layerSize / 3) <= j) {
					this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 7 });
					this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 8 });
				}

			}
			layerInd += layerSize;
		}

	}

}; // TODO

const Point3& PointSphere::getCoordinate(size_t ind) { return this->mCoordinates.at(ind); }; // TODO
const size_t PointSphere::getNPoints() { return this->mCoordinates.size(); };
const std::pair<size_t, size_t>& PointSphere::getEdge(size_t ind) { return this->mEdges.at(ind); }
const size_t PointSphere::getNEdges() { return this->mEdges.size(); }
double PointSphere::getConcA(size_t ind) { return 0; }; // TODO
double PointSphere::getConcB(size_t ind) { return 0; }; // TODO
