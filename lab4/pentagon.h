#pragma once
#include "polygon.h"

class Pentagon : public Polygon {
public:
    Pentagon();
    Pentagon(Point a, Point b, Point c, Point d, Point e);
    Pentagon(const Pentagon& other) = default;

    bool isRegular() const;

    const char* name() const override;
    Polygon* clone() const override;

protected:
    bool isValid(const std::vector<Point>& points) const override;
};
