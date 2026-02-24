#include "math/MathOperators.h"

namespace Math {

// LinearOperator implementation
LinearOperator::LinearOperator(const Matrix& mat) : matrix_(mat) {}

Vector LinearOperator::apply(const Vector& input) const {
    return matrix_ * input;
}

std::unique_ptr<MathOperator> LinearOperator::clone() const {
    return std::make_unique<LinearOperator>(matrix_);
}

// NonlinearOperator implementation
NonlinearOperator::NonlinearOperator(
    std::function<Vector(const Vector&)> func, size_t size)
    : func_(std::move(func)), input_size_(size) {}

Vector NonlinearOperator::apply(const Vector& input) const {
    if (input.size() != input_size_) {
        throw std::invalid_argument("Input vector size mismatch");
    }
    return func_(input);
}

std::unique_ptr<MathOperator> NonlinearOperator::clone() const {
    return std::make_unique<NonlinearOperator>(func_, input_size_);
}

// CompositeOperator implementation
void CompositeOperator::addOperator(std::unique_ptr<MathOperator> op) {
    operators_.push_back(std::move(op));
}

Vector CompositeOperator::apply(const Vector& input) const {
    if (operators_.empty()) {
        return input;
    }
    
    Vector result = input;
    for (const auto& op : operators_) {
        result = op->apply(result);
    }
    return result;
}

std::unique_ptr<MathOperator> CompositeOperator::clone() const {
    auto composite = std::make_unique<CompositeOperator>();
    for (const auto& op : operators_) {
        composite->addOperator(op->clone());
    }
    return composite;
}

} // namespace Math
