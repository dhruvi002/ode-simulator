#include "math/Vector.h"
#include <algorithm>
#include <cstring>

namespace Math {

Vector::Vector(size_t size) 
    : data_(std::make_unique<double[]>(size)), size_(size) {
    std::fill(data_.get(), data_.get() + size_, 0.0);
}

Vector::Vector(size_t size, double init_value) 
    : data_(std::make_unique<double[]>(size)), size_(size) {
    std::fill(data_.get(), data_.get() + size_, init_value);
}

Vector::Vector(const std::vector<double>& values) 
    : data_(std::make_unique<double[]>(values.size())), size_(values.size()) {
    std::copy(values.begin(), values.end(), data_.get());
}

// Copy constructor
Vector::Vector(const Vector& other) 
    : data_(std::make_unique<double[]>(other.size_)), size_(other.size_) {
    std::copy(other.data_.get(), other.data_.get() + size_, data_.get());
}

// Move constructor
Vector::Vector(Vector&& other) noexcept 
    : data_(std::move(other.data_)), size_(other.size_) {
    other.size_ = 0;
}

// Copy assignment
Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        data_ = std::make_unique<double[]>(other.size_);
        size_ = other.size_;
        std::copy(other.data_.get(), other.data_.get() + size_, data_.get());
    }
    return *this;
}

// Move assignment
Vector& Vector::operator=(Vector&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

double& Vector::operator[](size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Vector index out of range");
    }
    return data_[index];
}

const double& Vector::operator[](size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Vector index out of range");
    }
    return data_[index];
}

Vector Vector::operator+(const Vector& other) const {
    if (size_ != other.size_) {
        throw std::invalid_argument("Vector dimensions must match for addition");
    }
    Vector result(size_);
    for (size_t i = 0; i < size_; ++i) {
        result[i] = data_[i] + other.data_[i];
    }
    return result;
}

Vector Vector::operator-(const Vector& other) const {
    if (size_ != other.size_) {
        throw std::invalid_argument("Vector dimensions must match for subtraction");
    }
    Vector result(size_);
    for (size_t i = 0; i < size_; ++i) {
        result[i] = data_[i] - other.data_[i];
    }
    return result;
}

Vector Vector::operator*(double scalar) const {
    Vector result(size_);
    for (size_t i = 0; i < size_; ++i) {
        result[i] = data_[i] * scalar;
    }
    return result;
}

Vector Vector::operator/(double scalar) const {
    if (std::abs(scalar) < 1e-14) {
        throw std::invalid_argument("Division by zero");
    }
    Vector result(size_);
    for (size_t i = 0; i < size_; ++i) {
        result[i] = data_[i] / scalar;
    }
    return result;
}

Vector& Vector::operator+=(const Vector& other) {
    if (size_ != other.size_) {
        throw std::invalid_argument("Vector dimensions must match");
    }
    for (size_t i = 0; i < size_; ++i) {
        data_[i] += other.data_[i];
    }
    return *this;
}

Vector& Vector::operator-=(const Vector& other) {
    if (size_ != other.size_) {
        throw std::invalid_argument("Vector dimensions must match");
    }
    for (size_t i = 0; i < size_; ++i) {
        data_[i] -= other.data_[i];
    }
    return *this;
}

Vector& Vector::operator*=(double scalar) {
    for (size_t i = 0; i < size_; ++i) {
        data_[i] *= scalar;
    }
    return *this;
}

Vector& Vector::operator/=(double scalar) {
    if (std::abs(scalar) < 1e-14) {
        throw std::invalid_argument("Division by zero");
    }
    for (size_t i = 0; i < size_; ++i) {
        data_[i] /= scalar;
    }
    return *this;
}

double Vector::norm() const {
    double sum = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        sum += data_[i] * data_[i];
    }
    return std::sqrt(sum);
}

double Vector::dot(const Vector& other) const {
    if (size_ != other.size_) {
        throw std::invalid_argument("Vector dimensions must match for dot product");
    }
    double result = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        result += data_[i] * other.data_[i];
    }
    return result;
}

void Vector::fill(double value) {
    std::fill(data_.get(), data_.get() + size_, value);
}

Vector operator*(double scalar, const Vector& vec) {
    return vec * scalar;
}

} // namespace Math
