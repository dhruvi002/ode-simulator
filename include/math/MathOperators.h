#ifndef MATH_OPERATORS_H
#define MATH_OPERATORS_H

#include "math/Vector.h"
#include "math/Matrix.h"
#include <functional>
#include <memory>

namespace Math {

// Abstract base class for mathematical operators (demonstrates polymorphism)
class MathOperator {
public:
    virtual ~MathOperator() = default;
    virtual Vector apply(const Vector& input) const = 0;
    virtual std::unique_ptr<MathOperator> clone() const = 0;
};

// Linear operator (Matrix-based)
class LinearOperator : public MathOperator {
private:
    Matrix matrix_;

public:
    explicit LinearOperator(const Matrix& mat);
    Vector apply(const Vector& input) const override;
    std::unique_ptr<MathOperator> clone() const override;
    const Matrix& getMatrix() const { return matrix_; }
};

// Nonlinear operator (Function-based)
class NonlinearOperator : public MathOperator {
private:
    std::function<Vector(const Vector&)> func_;
    size_t input_size_;

public:
    NonlinearOperator(std::function<Vector(const Vector&)> func, size_t size);
    Vector apply(const Vector& input) const override;
    std::unique_ptr<MathOperator> clone() const override;
};

// Composite operator (combines operators - demonstrates composition)
class CompositeOperator : public MathOperator {
private:
    std::vector<std::unique_ptr<MathOperator>> operators_;

public:
    CompositeOperator() = default;
    void addOperator(std::unique_ptr<MathOperator> op);
    Vector apply(const Vector& input) const override;
    std::unique_ptr<MathOperator> clone() const override;
};

// Template-based operator factory (template metaprogramming)
template<typename T>
class OperatorFactory {
public:
    static std::unique_ptr<MathOperator> create(const T& data);
};

// Specializations
template<>
class OperatorFactory<Matrix> {
public:
    static std::unique_ptr<MathOperator> create(const Matrix& mat) {
        return std::make_unique<LinearOperator>(mat);
    }
};

template<>
class OperatorFactory<std::function<Vector(const Vector&)>> {
public:
    static std::unique_ptr<MathOperator> create(
        const std::function<Vector(const Vector&)>& func, size_t size) {
        return std::make_unique<NonlinearOperator>(func, size);
    }
};

} // namespace Math

#endif // MATH_OPERATORS_H
