#include "geo_set.h"
#include <utility>

GeoCoordinateSet::GeoCoordinateSet() : data_(nullptr), size_(0), capacity_(0) {}

GeoCoordinateSet::GeoCoordinateSet(const GeoCoordinateSet& other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = new GeoCoordinate[capacity_];
        for (std::size_t i = 0; i < size_; i++) {
            data_[i] = other.data_[i];
        }
    }
}

GeoCoordinateSet::GeoCoordinateSet(GeoCoordinateSet&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(const GeoCoordinateSet& other) {
    if (this != &other) {
        GeoCoordinateSet tmp(other);
        swap(tmp);
    }
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(GeoCoordinateSet&& other) noexcept {
    if (this != &other) {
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

GeoCoordinateSet::~GeoCoordinateSet() {
    delete[] data_;
}

void GeoCoordinateSet::swap(GeoCoordinateSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

std::size_t GeoCoordinateSet::lower_bound(const GeoCoordinate& c) const {
    std::size_t left = 0;
    std::size_t right = size_;
    while (left < right) {
        std::size_t mid = left + (right - left) / 2;
        if (data_[mid] < c) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

void GeoCoordinateSet::grow() {
    std::size_t new_capacity = capacity_ * 2;
    if (capacity_ == 0) {
        new_capacity = 4;
    }
    GeoCoordinate* new_data = new GeoCoordinate[new_capacity];
    for (std::size_t i = 0; i < size_; i++) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

void GeoCoordinateSet::push_back(const GeoCoordinate& c) {
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = c;
    size_++;
}

bool GeoCoordinateSet::add(const GeoCoordinate& c) {
    if (!c.is_valid()) {
        return false;
    }
    std::size_t pos = lower_bound(c);
    if (pos < size_ && data_[pos] == c) {
        return false;
    }
    if (size_ == capacity_) {
        grow();
    }
    for (std::size_t i = size_; i > pos; i--) {
        data_[i] = data_[i - 1];
    }
    data_[pos] = c;
    size_++;
    return true;
}

bool GeoCoordinateSet::remove(const GeoCoordinate& c) {
    std::size_t pos = lower_bound(c);
    if (pos >= size_ || data_[pos] != c) {
        return false;
    }
    for (std::size_t i = pos; i + 1 < size_; i++) {
        data_[i] = data_[i + 1];
    }
    size_--;
    return true;
}

bool GeoCoordinateSet::contains(const GeoCoordinate& c) const {
    std::size_t pos = lower_bound(c);
    return pos < size_ && data_[pos] == c;
}

bool GeoCoordinateSet::operator()(const GeoCoordinate& c) const {
    return contains(c);
}

std::size_t GeoCoordinateSet::size() const {
    return size_;
}

std::size_t GeoCoordinateSet::capacity() const {
    return capacity_;
}

bool GeoCoordinateSet::empty() const {
    return size_ == 0;
}

GeoCoordinateSet& GeoCoordinateSet::operator+=(const GeoCoordinate& c) {
    add(c);
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator-=(const GeoCoordinate& c) {
    remove(c);
    return *this;
}

GeoCoordinateSet GeoCoordinateSet::operator|(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.push_back(data_[i]);
            i++;
        } else if (other.data_[j] < data_[i]) {
            result.push_back(other.data_[j]);
            j++;
        } else {
            result.push_back(data_[i]);
            i++;
            j++;
        }
    }
    while (i < size_) {
        result.push_back(data_[i]);
        i++;
    }
    while (j < other.size_) {
        result.push_back(other.data_[j]);
        j++;
    }
    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator&(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            i++;
        } else if (other.data_[j] < data_[i]) {
            j++;
        } else {
            result.push_back(data_[i]);
            i++;
            j++;
        }
    }
    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator-(const GeoCoordinateSet& other) const {
    GeoCoordinateSet result;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            result.push_back(data_[i]);
            i++;
        } else if (other.data_[j] < data_[i]) {
            j++;
        } else {
            i++;
            j++;
        }
    }
    while (i < size_) {
        result.push_back(data_[i]);
        i++;
    }
    return result;
}

bool GeoCoordinateSet::operator==(const GeoCoordinateSet& other) const {
    if (size_ != other.size_) {
        return false;
    }
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] != other.data_[j]) {
            return false;
        }
        i++;
        j++;
    }
    return true;
}

bool GeoCoordinateSet::operator!=(const GeoCoordinateSet& other) const {
    return !(*this == other);
}

bool GeoCoordinateSet::operator<=(const GeoCoordinateSet& other) const {
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < size_ && j < other.size_) {
        if (data_[i] < other.data_[j]) {
            return false;
        } else if (other.data_[j] < data_[i]) {
            j++;
        } else {
            i++;
            j++;
        }
    }
    return i == size_;
}

std::ostream& operator<<(std::ostream& out, const GeoCoordinateSet& s) {
    if (s.size_ == 0) {
        out << "{ }";
        return out;
    }
    out << "{ ";
    for (std::size_t i = 0; i < s.size_; i++) {
        out << s.data_[i];
        if (i + 1 < s.size_) {
            out << ", ";
        }
    }
    out << " }";
    return out;
}
