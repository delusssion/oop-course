#include "pentagon.h"
#include <cmath>

Pentagon::Pentagon()
    : Pentagon(Point{0.0, 0.0}, Point{2.0, 0.0}, Point{3.0, 2.0}, Point{1.0, 3.0}, Point{-1.0, 2.0}) {
}

Pentagon::Pentagon(Point a, Point b, Point c, Point d, Point e) : Polygon(5) {
    setVertices({a, b, c, d, e});
}

bool Pentagon::isRegular() const {
    double s = sideLength(0);
    double d = distance(vertex(0), vertex(2));
    for (std::size_t i = 0; i < 5; i++) {
        if (std::fabs(sideLength(i) - s) > EPS) {
            return false;
        }
        if (std::fabs(distance(vertex(i), vertex((i + 2) % 5)) - d) > EPS) {
            return false;
        }
    }
    return true;
}

const char* Pentagon::name() const {
    return "Pentagon";
}

Polygon* Pentagon::clone() const {
    return new Pentagon(*this);
}

bool Pentagon::isValid(const std::vector<Point>& points) const {
    return points.size() == 5 && shoelaceArea(points) > EPS;
}
