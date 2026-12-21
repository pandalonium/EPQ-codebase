#include "SphericalPoints.h"
#include <algorithm>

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
		{0.5, 0.8090169943749475, 0 }
	};
	for (size_t i = 0; i < 12; i++) {
		this->mCoordinates.push_back(ICO_VERTICES.at(i) * (1.0 / abs(ICO_VERTICES.at(i))));
	}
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
	const std::vector<std::pair<size_t,size_t>> ICO_EDGES = {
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
	double sd_rcpl = (1.0 / subdivisions);
	double t = 0;
	for (size_t i = 0; i < 30; i++) {
		const auto& [startI, endI] = ICO_EDGES.at(i);
		const Point3& start = ICO_VERTICES.at(startI);
		const Point3& end = ICO_VERTICES.at(endI);
		for (size_t j = 1; j <= subdivisions - 1; j++) {
			t = j * sd_rcpl;
			Point3 lerp = end * (1 - t) + start * t;
			this->mCoordinates.push_back(lerp * (1 / abs(lerp)));
		}
	}
	const std::vector<TriangleInds> FACE_ALL_EDGES = {
		{ 0,  1,  5, },
		{ 0,  2,  6, },
		{ 1,  3,  19 },
		{ 2,  4,  24 },
		{ 3,  4,  28 },
		{ 5,  7,  20 },
		{ 6,  8,  25 },
		{ 7,  8,  29 },
		{ 9,  10, 14 },
		{ 9,  11, 15 },
		{ 10, 12, 21 },
		{ 11, 13, 26 },
		{ 12, 13, 28 },
		{ 14, 16, 22 },
		{ 15, 17, 27 },
		{ 16, 17, 29 },
		{ 18, 19, 21 },
		{ 18, 20, 22 },
		{ 23, 24, 26 },
		{ 23, 25, 27 },
	};



	this->mNPoints = 10 * (subdivisions + 1) * (subdivisions + 2);
	std::vector<std::vector<std::vector<Point3>>> subdividedFaces;
	std::vector<size_t> lastLayerInds;
	std::vector<std::vector<Point3>> outerLayers;
	subdividedFaces.reserve(20);
	for (size_t faceInd = 0; faceInd < 20; faceInd++) {
		// Index of point j of layer i and subdivisions n with start ind s:
		// x = (n % 3) + 3*i
		// s + x*(x+1) / 2 + j
		const TriangleInds& triangle = ICO_FACES.at(faceInd);
		auto subdivided = subdivideFace({ ICO_VERTICES.at(triangle.a),ICO_VERTICES.at(triangle.b),ICO_VERTICES.at(triangle.c)},subdivisions);
		std::vector<std::vector<Point3>> layers;
		layers.reserve(subdivisions / 3 + 1);
		// Work from the middle of a face outwards
		for (int i = subdivisions % 3;i <= subdivisions;i += 3) {
			std::vector<Point3> layer = subTriangle(subdivided, subdivisions, i);
			layers.push_back(layer);
		}
		const TriangleInds& sides = FACE_ALL_EDGES[faceInd];
		size_t side1 = sides.a;
		bool side1order = ICO_EDGES.at(side1).first == ICO_FACES.at(faceInd).a;
		size_t side2 = sides.b;
		bool side2order = ICO_EDGES.at(side2).first == ICO_FACES.at(faceInd).b;
		size_t side3 = sides.c;
		bool side3order = ICO_EDGES.at(side3).first == ICO_FACES.at(faceInd).b;
		size_t startInd = this->mCoordinates.size();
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
				if (i == layers.size() - 2) {
					if (j==0) {
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side3 + (side3order ? subdivisions - 2 : 0) });
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side3 + (side3order ? subdivisions - 3 : 1) });
					}
					if (0 <= j and j <= layerSize / 3) {
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side1 + (side1order ? j : subdivisions - 1 - j) });
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side1 + (side1order ? j+1 : subdivisions -2 - j) });
					}
					if (layerSize / 3 <= j and j <= 2 * (layerSize / 3)) {
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side2 + (side2order ? j - layerWidth + 1 : subdivisions-2 - j + layerWidth) });
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side2 + (side2order ? j - layerWidth + 2 : subdivisions - 3 - j + layerWidth) });
					}
					if (2 * (layerSize / 3) <= j) {
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side3 + (side3order ? j - layerWidth * 2 : subdivisions - 1 - j + 2 * layerWidth) });
						this->mEdges.push_back({ layerInd + j, 12 + (subdivisions - 1) * side3 + (side3order ? j - layerWidth * 2 + 1 : subdivisions - 2 - j + 2*layerWidth)});
					}


				}
				else {
					if (j == 0) {
						this->mEdges.push_back({ layerInd + j, layerInd + 2 * layerSize + j + 7 });
						this->mEdges.push_back({ layerInd + j, layerInd + 2 * layerSize + j + 8 });
					}
					if (0 <= j and j <= layerSize / 3) {
						this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 1 });
						this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 2 });
					}
					if (layerSize / 3 <= j and j <= 2 * (layerSize / 3)) {
						this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 4 });
						this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 5 });
					}
					if (2 * (layerSize / 3) <= j) {
						this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 7 });
						this->mEdges.push_back({ layerInd + j, layerInd + layerSize + j + 8 });
					}
				}

			}
			layerInd += layerSize;
			// Side 1 - Side 2
			this->mEdges.push_back({ 12 + (subdivisions - 1) * side1 + (side1order ? subdivisions - 2 : 0), 12 + (subdivisions - 1) * side2 + (side2order ? 0 : subdivisions - 2) });
			// Side 2 - Side 3
			this->mEdges.push_back({ 12 + (subdivisions - 1) * side2 + (side2order ? subdivisions - 2 : 0), 12 + (subdivisions - 1) * side3 + (side3order ? 0 : subdivisions - 2) });
			// Side 3 - Side 1
			this->mEdges.push_back({ 12 + (subdivisions - 1) * side3 + (side3order ? subdivisions - 2 : 0), 12 + (subdivisions - 1) * side1 + (side1order ? 0 : subdivisions - 2) });
		}
		for (size_t i = 0; i < 30; i++) {
			const auto& [end, start] = ICO_EDGES.at(i);
			this->mEdges.push_back({ start, 12 + (subdivisions - 1) * i });
			for (size_t j = 0; j < subdivisions - 2;j++) {
				this->mEdges.push_back({ 12 + (subdivisions - 1) * i + j, 12 + (subdivisions - 1) * i + j + 1 });
			}
			this->mEdges.push_back({ 12 + (subdivisions - 1) * (i + 1) - 1, end });
		}
	}

}; // TODO

const Point3& PointSphere::getCoordinate(size_t ind) { return this->mCoordinates.at(ind); }; // TODO
const size_t PointSphere::getNPoints() { return this->mCoordinates.size(); };
const std::pair<size_t, size_t>& PointSphere::getEdge(size_t ind) { return this->mEdges.at(ind); }
const size_t PointSphere::getNEdges() { return this->mEdges.size(); }
double PointSphere::getConcA(size_t ind) { return 0; }; // TODO
double PointSphere::getConcB(size_t ind) { return 0; }; // TODO
