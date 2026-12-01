#pragma once
#include "polygon.h"

class Triangle : public Polygon {
public:
    Triangle();
    Triangle(Point a, Point b, Point c);
    Triangle(const Triangle& other) = default;

    bool isEquilateral() const;

    const char* name() const override;
    Polygon* clone() const override;

protected:
    bool isValid(const std::vector<Point>& points) const override;
};
