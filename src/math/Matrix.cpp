#include "math/Matrix.h"
#include <algorithm>

namespace Math {

Matrix::Matrix(size_t rows, size_t cols) 
    : data_(std::make_unique<double[]>(rows * cols)), 
      rows_(rows), 
      cols_(cols) {
    std::fill(data_.get(), data_.get() + rows * cols, 0.0);
}

Matrix::Matrix(size_t rows, size_t cols, double init_value) 
    : data_(std::make_unique<double[]>(rows * cols)), 
      rows_(rows), 
      cols_(cols) {
    std::fill(data_.get(), data_.get() + rows * cols, init_value);
}

Matrix::Matrix(const Matrix& other) 
    : data_(std::make_unique<double[]>(other.rows_ * other.cols_)),
      rows_(other.rows_),
      cols_(other.cols_) {
    std::copy(other.data_.get(), 
              other.data_.get() + rows_ * cols_, 
              data_.get());
}

Matrix::Matrix(Matrix&& other) noexcept 
    : data_(std::move(other.data_)),
      rows_(other.rows_),
      cols_(other.cols_) {
    other.rows_ = 0;
    other.cols_ = 0;
}

Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        data_ = std::make_unique<double[]>(other.rows_ * other.cols_);
        rows_ = other.rows_;
        cols_ = other.cols_;
        std::copy(other.data_.get(), 
                  other.data_.get() + rows_ * cols_, 
                  data_.get());
    }
    return *this;
}

Matrix& Matrix::operator=(Matrix&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        rows_ = other.rows_;
        cols_ = other.cols_;
        other.rows_ = 0;
        other.cols_ = 0;
    }
    return *this;
}

double& Matrix::operator()(size_t i, size_t j) {
    if (i >= rows_ || j >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[index(i, j)];
}

const double& Matrix::operator()(size_t i, size_t j) const {
    if (i >= rows_ || j >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[index(i, j)];
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix dimensions must match");
    }
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < rows_ * cols_; ++i) {
        result.data_[i] = data_[i] + other.data_[i];
    }
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix dimensions must match");
    }
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < rows_ * cols_; ++i) {
        result.data_[i] = data_[i] - other.data_[i];
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols_ != other.rows_) {
        throw std::invalid_argument("Invalid matrix dimensions for multiplication");
    }
    Matrix result(rows_, other.cols_);
    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j < other.cols_; ++j) {
            double sum = 0.0;
            for (size_t k = 0; k < cols_; ++k) {
                sum += (*this)(i, k) * other(k, j);
            }
            result(i, j) = sum;
        }
    }
    return result;
}

Matrix Matrix::operator*(double scalar) const {
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < rows_ * cols_; ++i) {
        result.data_[i] = data_[i] * scalar;
    }
    return result;
}

Vector Matrix::operator*(const Vector& vec) const {
    if (cols_ != vec.size()) {
        throw std::invalid_argument("Matrix columns must match vector size");
    }
    Vector result(rows_);
    for (size_t i = 0; i < rows_; ++i) {
        double sum = 0.0;
        for (size_t j = 0; j < cols_; ++j) {
            sum += (*this)(i, j) * vec[j];
        }
        result[i] = sum;
    }
    return result;
}

Matrix& Matrix::operator+=(const Matrix& other) {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix dimensions must match");
    }
    for (size_t i = 0; i < rows_ * cols_; ++i) {
        data_[i] += other.data_[i];
    }
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix dimensions must match");
    }
    for (size_t i = 0; i < rows_ * cols_; ++i) {
        data_[i] -= other.data_[i];
    }
    return *this;
}

Matrix& Matrix::operator*=(double scalar) {
    for (size_t i = 0; i < rows_ * cols_; ++i) {
        data_[i] *= scalar;
    }
    return *this;
}

Matrix Matrix::transpose() const {
    Matrix result(cols_, rows_);
    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j < cols_; ++j) {
            result(j, i) = (*this)(i, j);
        }
    }
    return result;
}

void Matrix::fill(double value) {
    std::fill(data_.get(), data_.get() + rows_ * cols_, value);
}

Matrix Matrix::identity(size_t size) {
    Matrix result(size, size);
    for (size_t i = 0; i < size; ++i) {
        result(i, i) = 1.0;
    }
    return result;
}

Matrix Matrix::zeros(size_t rows, size_t cols) {
    return Matrix(rows, cols);
}

Matrix operator*(double scalar, const Matrix& mat) {
    return mat * scalar;
}

} // namespace Math
