#include "square.h"
#include <cmath>

Square::Square() : Square(Point{0.0, 0.0}, Point{1.0, 0.0}, Point{1.0, 1.0}, Point{0.0, 1.0}) {
}

Square::Square(Point a, Point b, Point c, Point d) : Polygon(4) {
    setVertices({a, b, c, d});
}

double Square::side() const {
    return sideLength(0);
}

const char* Square::name() const {
    return "Square";
}

Polygon* Square::clone() const {
    return new Square(*this);
}

double Square::perimeter() const {
    return 4.0 * side();
}

bool Square::isValid(const std::vector<Point>& points) const {
    if (points.size() != 4) {
        return false;
    }
    double s = distance(points[0], points[1]);
    if (s < EPS) {
        return false;
    }
    for (std::size_t i = 1; i < 4; i++) {
        if (std::fabs(distance(points[i], points[(i + 1) % 4]) - s) > EPS) {
            return false;
        }
    }
    double d1 = distance(points[0], points[2]);
    double d2 = distance(points[1], points[3]);
    return std::fabs(d1 - d2) < EPS;
}
