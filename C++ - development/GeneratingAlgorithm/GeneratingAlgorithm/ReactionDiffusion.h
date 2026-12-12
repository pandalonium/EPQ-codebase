#pragma once
#include <cmath>
#include <memory>
#include "SphericalPoints.h"

class ReactionDiffusionModel {
public:
	ReactionDiffusionModel();
	void tick(double dt);
	void setRadius(double radius);
private:
	std::unique_ptr<PointSphere> mpPointSphere;
	double mRadius;
	double mFeedRate;
	double mKillRate;
	double mDiffusionRateA;
	double mDiffusionRateB;

};