#include "polygon_collection.h"
#include <stdexcept>
#include <utility>

PolygonCollection::PolygonCollection() : data_(nullptr), size_(0), capacity_(0) {}

PolygonCollection::PolygonCollection(const PolygonCollection& other) : data_(nullptr), size_(0), capacity_(0) {
    if (other.size_ == 0) {
        return;
    }
    data_ = new Polygon*[other.size_];
    capacity_ = other.size_;
    for (std::size_t i = 0; i < other.size_; i++) {
        data_[i] = other.data_[i]->clone();
        size_++;
    }
}

PolygonCollection::PolygonCollection(PolygonCollection&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

PolygonCollection& PolygonCollection::operator=(const PolygonCollection& other) {
    if (this != &other) {
        PolygonCollection tmp(other);
        swap(tmp);
    }
    return *this;
}

PolygonCollection& PolygonCollection::operator=(PolygonCollection&& other) noexcept {
    if (this != &other) {
        clear();
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

PolygonCollection::~PolygonCollection() {
    clear();
    delete[] data_;
}

void PolygonCollection::swap(PolygonCollection& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void PolygonCollection::add(Polygon* polygon) {
    if (polygon == nullptr) {
        return;
    }
    if (size_ == capacity_) {
        std::size_t new_capacity = capacity_ * 2;
        if (capacity_ == 0) {
            new_capacity = 4;
        }
        Polygon** new_data = new Polygon*[new_capacity];
        for (std::size_t i = 0; i < size_; i++) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }
    data_[size_] = polygon;
    size_++;
}

bool PolygonCollection::remove(std::size_t index) {
    if (index >= size_) {
        return false;
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; i++) {
        data_[i] = data_[i + 1];
    }
    size_--;
    return true;
}

void PolygonCollection::clear() {
    for (std::size_t i = 0; i < size_; i++) {
        delete data_[i];
        data_[i] = nullptr;
    }
    size_ = 0;
}

std::size_t PolygonCollection::size() const {
    return size_;
}

bool PolygonCollection::empty() const {
    return size_ == 0;
}

Polygon& PolygonCollection::operator[](std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("PolygonCollection index out of range");
    }
    return *data_[index];
}

const Polygon& PolygonCollection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("PolygonCollection index out of range");
    }
    return *data_[index];
}

double PolygonCollection::totalMetric() const {
    double sum = 0;
    for (std::size_t i = 0; i < size_; i++) {
        sum += data_[i]->metric();
    }
    return sum;
}

void PolygonCollection::printAll(std::ostream& out) const {
    for (std::size_t i = 0; i < size_; i++) {
        out << i << ") " << *data_[i] << std::endl;
    }
}
