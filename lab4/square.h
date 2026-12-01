#pragma once
#include "polygon.h"

class Square : public Polygon {
public:
    Square();
    Square(Point a, Point b, Point c, Point d);
    Square(const Square& other) = default;

    double side() const;

    const char* name() const override;
    Polygon* clone() const override;
    double perimeter() const override;

protected:
    bool isValid(const std::vector<Point>& points) const override;
};
