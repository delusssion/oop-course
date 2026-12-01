#include "triangle.h"
#include <cmath>

Triangle::Triangle() : Triangle(Point{0.0, 0.0}, Point{1.0, 0.0}, Point{0.0, 1.0}) {
}

Triangle::Triangle(Point a, Point b, Point c) : Polygon(3) {
    setVertices({a, b, c});
}

bool Triangle::isEquilateral() const {
    double a = sideLength(0);
    double b = sideLength(1);
    double c = sideLength(2);
    return std::fabs(a - b) < EPS && std::fabs(b - c) < EPS;
}

const char* Triangle::name() const {
    return "Triangle";
}

Polygon* Triangle::clone() const {
    return new Triangle(*this);
}

bool Triangle::isValid(const std::vector<Point>& points) const {
    return points.size() == 3 && shoelaceArea(points) > EPS;
}
