#include "selection.h"
#include <stdexcept>
#include <utility>

Selection::Selection() : data_(nullptr), size_(0), capacity_(0) {
}

Selection::Selection(const Selection& other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = std::make_unique<std::weak_ptr<Event>[]>(capacity_);
        for (std::size_t i = 0; i < size_; i++) {
            data_[i] = other.data_[i];
        }
    }
}

Selection::Selection(Selection&& other) noexcept
    : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection tmp(other);
        swap(tmp);
    }
    return *this;
}

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

void Selection::swap(Selection& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Selection::add(const std::weak_ptr<Event>& item) {
    if (size_ == capacity_) {
        std::size_t new_capacity = capacity_ * 2;
        if (capacity_ == 0) {
            new_capacity = 1;
        }
        std::unique_ptr<std::weak_ptr<Event>[]> new_data = std::make_unique<std::weak_ptr<Event>[]>(new_capacity);
        for (std::size_t i = 0; i < size_; i++) {
            new_data[i] = std::move(data_[i]);
        }
        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }
    data_[size_] = item;
    size_++;
}

std::weak_ptr<Event> Selection::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Selection::at: index out of range");
    }
    return data_[index];
}

std::size_t Selection::size() const {
    return size_;
}

std::size_t Selection::capacity() const {
    return capacity_;
}

bool Selection::empty() const {
    return size_ == 0;
}

std::size_t Selection::expiredCount() const {
    std::size_t count = 0;
    for (std::size_t i = 0; i < size_; i++) {
        if (data_[i].expired()) {
            count++;
        }
    }
    return count;
}

void Selection::print(std::ostream& out) const {
    out << "Записей в выборке: " << size_ << std::endl;
    for (std::size_t i = 0; i < size_; i++) {
        std::shared_ptr<Event> event = data_[i].lock();
        if (event) {
            out << *event << std::endl;
        } else {
            out << "<запись удалена>" << std::endl;
        }
    }
}
