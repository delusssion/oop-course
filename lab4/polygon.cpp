#include "polygon.h"
#include <cmath>
#include <stdexcept>

double distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

std::ostream& operator<<(std::ostream& out, Point p) {
    out << "(" << p.x << ", " << p.y << ")";
    return out;
}

double shoelaceArea(const std::vector<Point>& points) {
    double sum = 0.0;
    std::size_t n = points.size();
    for (std::size_t i = 0; i < n; i++) {
        Point a = points[i];
        Point b = points[(i + 1) % n];
        sum += a.x * b.y - b.x * a.y;
    }
    return 0.5 * std::fabs(sum);
}

Polygon::Polygon(std::size_t count) : points_(count, Point{0.0, 0.0}) {
}

std::size_t Polygon::vertexCount() const {
    return points_.size();
}

Point Polygon::vertex(std::size_t index) const {
    if (index >= points_.size()) {
        throw std::out_of_range("Polygon::vertex: index out of range");
    }
    return points_[index];
}

double Polygon::sideLength(std::size_t index) const {
    std::size_t next = (index + 1) % points_.size();
    return distance(vertex(index), vertex(next));
}

Point Polygon::center() const {
    Point c{0.0, 0.0};
    for (std::size_t i = 0; i < points_.size(); i++) {
        c.x += points_[i].x;
        c.y += points_[i].y;
    }
    c.x /= points_.size();
    c.y /= points_.size();
    return c;
}

double Polygon::metric() const {
    return shoelaceArea(points_);
}

double Polygon::perimeter() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < points_.size(); i++) {
        sum += sideLength(i);
    }
    return sum;
}

void Polygon::print(std::ostream& out) const {
    out << name() << ":";
    for (std::size_t i = 0; i < points_.size(); i++) {
        out << " " << points_[i];
    }
    out << " center=" << center() << " area=" << metric() << " perimeter=" << perimeter();
}

void Polygon::read(std::istream& in) {
    std::vector<Point> points(points_.size());
    for (std::size_t i = 0; i < points.size(); i++) {
        if (!(in >> points[i].x >> points[i].y)) {
            return;
        }
    }
    if (!isValid(points)) {
        in.setstate(std::ios::failbit);
        return;
    }
    points_ = points;
}

void Polygon::setVertices(const std::vector<Point>& points) {
    if (points.size() != points_.size() || !isValid(points)) {
        throw std::invalid_argument("invalid vertices for this polygon");
    }
    points_ = points;
}

Polygon::operator double() const {
    return metric();
}

bool Polygon::operator==(const Polygon& other) const {
    return std::fabs(metric() - other.metric()) < EPS;
}

bool Polygon::operator!=(const Polygon& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const Polygon& polygon) {
    polygon.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, Polygon& polygon) {
    polygon.read(in);
    return in;
}
