#pragma once
#include <cstddef>
#include <iostream>
#include "geo_coordinate.h"

class GeoCoordinateSet {
public:
    GeoCoordinateSet();
    GeoCoordinateSet(const GeoCoordinateSet& other);
    GeoCoordinateSet(GeoCoordinateSet&& other) noexcept;
    GeoCoordinateSet& operator=(const GeoCoordinateSet& other);
    GeoCoordinateSet& operator=(GeoCoordinateSet&& other) noexcept;
    ~GeoCoordinateSet();

    void swap(GeoCoordinateSet& other) noexcept;

    bool add(const GeoCoordinate& c);
    bool remove(const GeoCoordinate& c);
    bool contains(const GeoCoordinate& c) const;
    bool operator()(const GeoCoordinate& c) const;

    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;

    GeoCoordinateSet& operator+=(const GeoCoordinate& c);
    GeoCoordinateSet& operator-=(const GeoCoordinate& c);

    GeoCoordinateSet operator|(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator&(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator-(const GeoCoordinateSet& other) const;

    bool operator==(const GeoCoordinateSet& other) const;
    bool operator!=(const GeoCoordinateSet& other) const;
    bool operator<=(const GeoCoordinateSet& other) const;

    friend std::ostream& operator<<(std::ostream& out, const GeoCoordinateSet& s);

private:
    GeoCoordinate* data_;
    std::size_t size_;
    std::size_t capacity_;

    std::size_t lower_bound(const GeoCoordinate& c) const;
    void grow();
    void push_back(const GeoCoordinate& c);
};
