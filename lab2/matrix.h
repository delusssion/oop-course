#pragma once
#include <cstddef>
#include <iostream>

class Matrix {
public:
    Matrix();
    Matrix(std::size_t rows, std::size_t cols, double value = 0.0);
    Matrix(const Matrix& other);
    Matrix(Matrix&& other) noexcept;
    Matrix& operator=(Matrix other);
    ~Matrix();

    void swap(Matrix& other) noexcept;

    std::size_t rows() const;
    std::size_t cols() const;
    bool empty() const;

    double get(std::size_t r, std::size_t c) const;
    void set(std::size_t r, std::size_t c, double value);

    void add(const Matrix& other);
    void mul(const Matrix& other);
    void print(std::ostream& out) const;

    double trace() const;

private:
    double* data_;
    std::size_t rows_;
    std::size_t cols_;
};
