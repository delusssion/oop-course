#pragma once
#include <cstddef>
#include <iostream>
#include <vector>

const double EPS = 1e-6;

struct Point {
    double x;
    double y;
};

double distance(Point a, Point b);
std::ostream& operator<<(std::ostream& out, Point p);

class Polygon {
public:
    virtual ~Polygon() = default;

    Polygon& operator=(const Polygon&) = delete;

    virtual const char* name() const = 0;
    virtual Polygon* clone() const = 0;

    std::size_t vertexCount() const;
    Point vertex(std::size_t index) const;
    double sideLength(std::size_t index) const;
    Point center() const;

    virtual double metric() const;
    virtual double perimeter() const;
    virtual void print(std::ostream& out) const;
    virtual void read(std::istream& in);

    explicit operator double() const;
    bool operator==(const Polygon& other) const;
    bool operator!=(const Polygon& other) const;

protected:
    explicit Polygon(std::size_t count);
    Polygon(const Polygon&) = default;

    void setVertices(const std::vector<Point>& points);
    virtual bool isValid(const std::vector<Point>& points) const = 0;

private:
    std::vector<Point> points_;
};

double shoelaceArea(const std::vector<Point>& points);

std::ostream& operator<<(std::ostream& out, const Polygon& polygon);
std::istream& operator>>(std::istream& in, Polygon& polygon);
