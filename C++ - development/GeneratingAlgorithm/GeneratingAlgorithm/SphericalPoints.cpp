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

PointSphere::PointSphere(double radius, int subdivisions)
	: mCoordinates(20 + (subdivisions-1) * 30, Point3(0, 0, 0))
{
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
		{0, 1, 4},		// 0
		{0, 1, 6},		// 1
		{0, 4, 8},		// 2
		{0, 6, 9},		// 3
		{0, 8, 9},		// 4
		{1, 4, 10},		// 5
		{1, 6, 11},		// 6
		{1, 10, 11},	// 7
		{2, 3, 5},		// 8
		{2, 3, 7},		// 9
		{2, 5, 8},		// 10
		{2, 7, 9},		// 11
		{2, 8, 9},		// 12
		{3, 5, 10},		// 13
		{3, 7, 11},		// 14
		{3, 10, 11},	// 15
		{4, 5, 8},		// 16
		{4, 5, 10},		// 17
		{6, 7, 9},		// 18
		{6, 7, 11}		// 19
	};
	// Specifies which faces are responsible for 'finding' which of the main icosahedral vertices
	const std::vector<std::vector<size_t>> FACE_MAIN_VERTICES = {
		{ 0, 1, 4 },						// 0
		{ 6 },							// 1
		{ 8 },							// 2
		{ 9 },							// 3
		{},								// 4
		{ 10 },							// 5
		{ 11 },							// 6
		{},								// 7
		{ 2,3,5 },						// 8
		{ 7 },							// 9
		{},{},{},{},{},{},{},{},{}		// 10-19
	};

	const std::vector<std::pair<size_t, size_t>> ICO_EDGES = {
		{ 0,1 },   // 00
		{ 0,4 },   // 01
		{ 0,6 },   // 02
		{ 0,8 },   // 03
		{ 0,9 },   // 04
		{ 1,4 },   // 05
		{ 1,6 },   // 06
		{ 1,10 },  // 07
		{ 1,11 },  // 08
		{ 2,3 },   // 09
		{ 2,5 },   // 10
		{ 2,7 },   // 11
		{ 2,8 },   // 12
		{ 2,9 },   // 13
		{ 3,5 },   // 14
		{ 3,7 },   // 15
		{ 3,10 },  // 16
		{ 3,11 },  // 17
		{ 4,5 },   // 18
		{ 4,8 },   // 19
		{ 4,10 },  // 20
		{ 5,8 },   // 21
		{ 5,10 },  // 22
		{ 6,7 },   // 23
		{ 6,9 },   // 24
		{ 6,11 },  // 25
		{ 7,9 },   // 26
		{ 7,11 },  // 27
		{ 8,9 },   // 28
		{ 10,11 }, // 29
	};
	const std::vector<std::vector<size_t>> FACE_ALL_EDGES = {
		{ 0, 5, 1 },
		{ 0,6,2 },
		{ 1,19,3 },
		{ 2,24,4 },
		{ 3,28,4 },
		{ 5,20,7 },
		{ 6,25,8 },
		{ 7,29,8 },
		{ 9,14,10 },
		{ 9,15,11 },
		{ 10,21,12 },
		{ 11,26,13 },
		{ 12,28,13 },
		{ 14,22,16 },
		{ 15,27,17 },
		{ 16,29,17 },
		{ 18,21,19 },
		{ 18,22,20 },
		{ 23,26,24 },
		{ 23,27,25 },
	};

	// Specifies which faces are responsible for 'finding' which of the main icosahedral edges
	const std::vector<std::vector<size_t>> FACE_MAIN_EDGES = {
		{ 0,1,5 },						// 0
		{ 2,6 },						// 1
		{ 3,19 },						// 2
		{ 4,24 },						// 3
		{ 28 },							// 4
		{ 7,20 },						// 5
		{ 8,25 },						// 6
		{ 29 },							// 7
		{ 9,10,14 },					// 8
		{ 11,15 },						// 9
		{ 12,21 },							// 10
		{ 13,26 },							// 11
		{  },							// 12
		{ 16,22 },							// 13
		{ 17,27 },							// 14
		{  },							// 15
		{ 18 },							// 16
		{  },							// 17
		{ 23 },							// 18
		{  },							// 19
	};	

	this->mNPoints = 10 * (subdivisions + 1) * (subdivisions + 2);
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
