#include "matrix.h"
#include <stdexcept>
#include <utility>

Matrix::Matrix() : data_(nullptr), rows_(0), cols_(0) {
}

Matrix::Matrix(std::size_t rows, std::size_t cols, double value)
    : data_(nullptr), rows_(0), cols_(0) {
    if (rows == 0 || cols == 0) {
        return;
    }
    rows_ = rows;
    cols_ = cols;
    data_ = new double[rows_ * cols_];
    for (std::size_t i = 0; i < rows_ * cols_; i++) {
        data_[i] = value;
    }
}

Matrix::Matrix(const Matrix& other) : data_(nullptr), rows_(other.rows_), cols_(other.cols_) {
    if (other.data_ != nullptr) {
        data_ = new double[rows_ * cols_];
        for (std::size_t i = 0; i < rows_ * cols_; i++) {
            data_[i] = other.data_[i];
        }
    }
}

Matrix::Matrix(Matrix&& other) noexcept
    : data_(other.data_), rows_(other.rows_), cols_(other.cols_) {
    other.data_ = nullptr;
    other.rows_ = 0;
    other.cols_ = 0;
}

Matrix& Matrix::operator=(Matrix other) {
    swap(other);
    return *this;
}

Matrix::~Matrix() {
    delete[] data_;
}

void Matrix::swap(Matrix& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(rows_, other.rows_);
    std::swap(cols_, other.cols_);
}

std::size_t Matrix::rows() const {
    return rows_;
}

std::size_t Matrix::cols() const {
    return cols_;
}

bool Matrix::empty() const {
    return rows_ == 0;
}

double Matrix::get(std::size_t r, std::size_t c) const {
    if (r >= rows_ || c >= cols_) {
        throw std::out_of_range("Matrix::get: index out of range");
    }
    return data_[r * cols_ + c];
}

void Matrix::set(std::size_t r, std::size_t c, double value) {
    if (r >= rows_ || c >= cols_) {
        throw std::out_of_range("Matrix::set: index out of range");
    }
    data_[r * cols_ + c] = value;
}

void Matrix::add(const Matrix& other) {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix::add: sizes do not match");
    }
    for (std::size_t i = 0; i < rows_ * cols_; i++) {
        data_[i] += other.data_[i];
    }
}

void Matrix::mul(const Matrix& other) {
    if (cols_ != other.rows_) {
        throw std::invalid_argument("Matrix::mul: cols of left != rows of right");
    }
    Matrix result(rows_, other.cols_);
    for (std::size_t r = 0; r < rows_; r++) {
        for (std::size_t c = 0; c < other.cols_; c++) {
            double sum = 0.0;
            for (std::size_t k = 0; k < cols_; k++) {
                sum += get(r, k) * other.get(k, c);
            }
            result.set(r, c, sum);
        }
    }
    swap(result);
}

void Matrix::print(std::ostream& out) const {
    for (std::size_t r = 0; r < rows_; r++) {
        out << "[";
        for (std::size_t c = 0; c < cols_; c++) {
            out << get(r, c);
            if (c + 1 < cols_) {
                out << ", ";
            }
        }
        out << "]" << std::endl;
    }
}

double Matrix::trace() const {
    if (rows_ != cols_) {
        throw std::invalid_argument("Matrix::trace: matrix is not square");
    }
    double sum = 0.0;
    for (std::size_t i = 0; i < rows_; i++) {
        sum += get(i, i);
    }
    return sum;
}
