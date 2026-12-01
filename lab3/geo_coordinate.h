#pragma once
#include <iostream>

class GeoCoordinate {
public:
    GeoCoordinate();
    GeoCoordinate(double latitude, double longitude);

    double latitude() const;
    double longitude() const;

    bool is_valid() const;

    bool operator==(const GeoCoordinate& other) const;
    bool operator!=(const GeoCoordinate& other) const;
    bool operator<(const GeoCoordinate& other) const;

    friend std::ostream& operator<<(std::ostream& out, const GeoCoordinate& c);

private:
    double latitude_;
    double longitude_;
};
