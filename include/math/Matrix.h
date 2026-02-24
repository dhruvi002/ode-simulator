#ifndef MATRIX_H
#define MATRIX_H

#include "math/Vector.h"
#include <memory>
#include <stdexcept>

namespace Math {

class Matrix {
private:
    std::unique_ptr<double[]> data_;
    size_t rows_;
    size_t cols_;

    size_t index(size_t i, size_t j) const {
        return i * cols_ + j;
    }

public:
    // Constructors
    Matrix(size_t rows, size_t cols);
    Matrix(size_t rows, size_t cols, double init_value);
    
    // Rule of Five
    Matrix(const Matrix& other);
    Matrix(Matrix&& other) noexcept;
    Matrix& operator=(const Matrix& other);
    Matrix& operator=(Matrix&& other) noexcept;
    ~Matrix() = default;

    // Accessors
    double& operator()(size_t i, size_t j);
    const double& operator()(size_t i, size_t j) const;
    
    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }

    // Matrix operations
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator*(double scalar) const;
    Vector operator*(const Vector& vec) const;
    
    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(double scalar);

    // Utility functions
    Matrix transpose() const;
    void fill(double value);
    static Matrix identity(size_t size);
    static Matrix zeros(size_t rows, size_t cols);
};

Matrix operator*(double scalar, const Matrix& mat);

} // namespace Math

#endif // MATRIX_H
