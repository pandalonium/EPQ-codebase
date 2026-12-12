#include "VolumeGenerator.h"

RadialStacker::RadialStacker() {}; // TODO
void RadialStacker::tick() {}; // TODO
void RadialStacker::triangulate() {}; // TODO
unsigned int RadialStacker::getStep() {
	return this->mStep; 
};

const std::vector<Triangle3>& RadialStacker::getTriangulation() {
	return this->triangulation;
}
