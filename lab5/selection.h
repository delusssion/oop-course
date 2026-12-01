#pragma once
#include <cstddef>
#include <iostream>
#include <memory>
#include "event.h"

class Selection {
public:
    Selection();
    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;
    ~Selection() = default;

    void swap(Selection& other) noexcept;

    void add(const std::weak_ptr<Event>& item);
    std::weak_ptr<Event> at(std::size_t index) const;

    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;
    std::size_t expiredCount() const;

    void print(std::ostream& out) const;

private:
    std::unique_ptr<std::weak_ptr<Event>[]> data_;
    std::size_t size_;
    std::size_t capacity_;
};
