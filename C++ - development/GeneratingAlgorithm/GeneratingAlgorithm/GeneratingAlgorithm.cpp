#include <iostream>
#include "utils.h"
#include "SphericalPoints.h"

int main()
{
    PointSphere sphere(1, 10);
    std::vector<Point3> points;
    points.reserve(sphere.getNPoints());
    for (size_t i = 0; i < sphere.getNPoints(); i++) {
        points.push_back(sphere.getCoordinate(i));
    }
    std::cout << "B=" << genLatexPoints(points) << "\n";
    

    std::vector<std::pair<size_t,size_t>> edges;
    edges.reserve(sphere.getNEdges());
    for (size_t i = 0; i < sphere.getNEdges(); i++) {
        edges.push_back(sphere.getEdge(i));
    }
    std::cout << "E=" << genLatex2DInt(edges);
    return 0;
}

