#include <iostream>
#include "utils.h"
#include "SphericalPoints.h"

int main()
{
    PointSphere sphere(1, 1000);
    std::cout << sphere.getNPoints();
    /*std::vector<Point3> points;
    points.reserve(sphere.getNPoints());
    for (size_t i = 0; i < sphere.getNPoints(); i++) {
        points.push_back(sphere.getCoordinate(i));
    }
    std::cout << genLatex3D(points);*/
    return 0;
}

