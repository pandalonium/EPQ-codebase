#pragma once
#include <vector>
#include <memory>
#include "SphericalPoints.h"
#include "ReactionDiffusion.h"

class RadialStacker {
public:
	RadialStacker();
	void tick();
	void triangulate();
	unsigned int getStep();
	const std::vector<Triangle3>& getTriangulation();
	
private:
	std::vector<std::unique_ptr<PointSphere>> mShells;
	ReactionDiffusionModel mRDModel;
	double mTimestep;
	unsigned int mStepsPerLayer;
	double mShellGap;
	unsigned int mStep;
	std::vector<Triangle3> triangulation;
};