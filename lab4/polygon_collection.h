#pragma once
#include <cstddef>
#include "polygon.h"

class PolygonCollection {
public:
    PolygonCollection();
    PolygonCollection(const PolygonCollection& other);
    PolygonCollection(PolygonCollection&& other) noexcept;
    PolygonCollection& operator=(const PolygonCollection& other);
    PolygonCollection& operator=(PolygonCollection&& other) noexcept;
    ~PolygonCollection();

    void swap(PolygonCollection& other) noexcept;

    void add(Polygon* polygon);
    bool remove(std::size_t index);
    void clear();

    std::size_t size() const;
    bool empty() const;
    Polygon& operator[](std::size_t index);
    const Polygon& operator[](std::size_t index) const;

    double totalMetric() const;
    void printAll(std::ostream& out) const;

private:
    Polygon** data_;
    std::size_t size_;
    std::size_t capacity_;
};
