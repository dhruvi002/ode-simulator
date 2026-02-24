#ifndef VECTOR_H
#define VECTOR_H

#include <memory>
#include <vector>
#include <stdexcept>
#include <cmath>

namespace Math {

class Vector {
private:
    std::unique_ptr<double[]> data_;
    size_t size_;

public:
    // Constructors
    explicit Vector(size_t size);
    Vector(size_t size, double init_value);
    Vector(const std::vector<double>& values);
    
    // Rule of Five (RAII compliance)
    Vector(const Vector& other);
    Vector(Vector&& other) noexcept;
    Vector& operator=(const Vector& other);
    Vector& operator=(Vector&& other) noexcept;
    ~Vector() = default;

    // Accessors
    double& operator[](size_t index);
    const double& operator[](size_t index) const;
    size_t size() const { return size_; }
    double* data() { return data_.get(); }
    const double* data() const { return data_.get(); }

    // Vector operations
    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    Vector operator*(double scalar) const;
    Vector operator/(double scalar) const;
    
    Vector& operator+=(const Vector& other);
    Vector& operator-=(const Vector& other);
    Vector& operator*=(double scalar);
    Vector& operator/=(double scalar);

    // Utility functions
    double norm() const;
    double dot(const Vector& other) const;
    void fill(double value);
};

// Non-member operator for scalar * vector
Vector operator*(double scalar, const Vector& vec);

} // namespace Math

#endif // VECTOR_H
