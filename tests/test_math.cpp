#include <gtest/gtest.h>
#include "math/Vector.h"
#include "math/Matrix.h"
#include "math/MathOperators.h"

using namespace Math;

// ============ Vector Tests ============

TEST(VectorTest, ConstructorAndSize) {
    Vector v1(5);
    EXPECT_EQ(v1.size(), 5);
    
    Vector v2(3, 2.5);
    EXPECT_EQ(v2.size(), 3);
    for (size_t i = 0; i < 3; ++i) {
        EXPECT_DOUBLE_EQ(v2[i], 2.5);
    }
}

TEST(VectorTest, CopyConstructor) {
    Vector v1(3, 1.5);
    Vector v2(v1);
    EXPECT_EQ(v2.size(), 3);
    EXPECT_DOUBLE_EQ(v2[0], 1.5);
    
    // Modify v1 and ensure v2 is independent
    v1[0] = 10.0;
    EXPECT_DOUBLE_EQ(v2[0], 1.5);
}

TEST(VectorTest, MoveConstructor) {
    Vector v1(3, 1.5);
    Vector v2(std::move(v1));
    EXPECT_EQ(v2.size(), 3);
    EXPECT_DOUBLE_EQ(v2[0], 1.5);
}

TEST(VectorTest, Assignment) {
    Vector v1(3, 2.0);
    Vector v2(5, 1.0);
    v2 = v1;
    EXPECT_EQ(v2.size(), 3);
    EXPECT_DOUBLE_EQ(v2[1], 2.0);
}

TEST(VectorTest, IndexAccess) {
    Vector v(3);
    v[0] = 1.0;
    v[1] = 2.0;
    v[2] = 3.0;
    
    EXPECT_DOUBLE_EQ(v[0], 1.0);
    EXPECT_DOUBLE_EQ(v[1], 2.0);
    EXPECT_DOUBLE_EQ(v[2], 3.0);
}

TEST(VectorTest, IndexOutOfRange) {
    Vector v(3);
    EXPECT_THROW(v[5], std::out_of_range);
}

TEST(VectorTest, Addition) {
    Vector v1({1.0, 2.0, 3.0});
    Vector v2({4.0, 5.0, 6.0});
    Vector result = v1 + v2;
    
    EXPECT_DOUBLE_EQ(result[0], 5.0);
    EXPECT_DOUBLE_EQ(result[1], 7.0);
    EXPECT_DOUBLE_EQ(result[2], 9.0);
}

TEST(VectorTest, AdditionDimensionMismatch) {
    Vector v1(3);
    Vector v2(5);
    EXPECT_THROW(v1 + v2, std::invalid_argument);
}

TEST(VectorTest, Subtraction) {
    Vector v1({5.0, 7.0, 9.0});
    Vector v2({1.0, 2.0, 3.0});
    Vector result = v1 - v2;
    
    EXPECT_DOUBLE_EQ(result[0], 4.0);
    EXPECT_DOUBLE_EQ(result[1], 5.0);
    EXPECT_DOUBLE_EQ(result[2], 6.0);
}

TEST(VectorTest, ScalarMultiplication) {
    Vector v({1.0, 2.0, 3.0});
    Vector result = v * 2.5;
    
    EXPECT_DOUBLE_EQ(result[0], 2.5);
    EXPECT_DOUBLE_EQ(result[1], 5.0);
    EXPECT_DOUBLE_EQ(result[2], 7.5);
}

TEST(VectorTest, ScalarMultiplicationCommutative) {
    Vector v({1.0, 2.0, 3.0});
    Vector result1 = v * 2.0;
    Vector result2 = 2.0 * v;
    
    EXPECT_DOUBLE_EQ(result1[0], result2[0]);
    EXPECT_DOUBLE_EQ(result1[1], result2[1]);
}

TEST(VectorTest, ScalarDivision) {
    Vector v({2.0, 4.0, 6.0});
    Vector result = v / 2.0;
    
    EXPECT_DOUBLE_EQ(result[0], 1.0);
    EXPECT_DOUBLE_EQ(result[1], 2.0);
    EXPECT_DOUBLE_EQ(result[2], 3.0);
}

TEST(VectorTest, DivisionByZero) {
    Vector v(3);
    EXPECT_THROW(v / 0.0, std::invalid_argument);
}

TEST(VectorTest, Norm) {
    Vector v({3.0, 4.0});
    EXPECT_DOUBLE_EQ(v.norm(), 5.0);
}

TEST(VectorTest, DotProduct) {
    Vector v1({1.0, 2.0, 3.0});
    Vector v2({4.0, 5.0, 6.0});
    double result = v1.dot(v2);
    
    EXPECT_DOUBLE_EQ(result, 32.0); // 1*4 + 2*5 + 3*6
}

TEST(VectorTest, CompoundAssignment) {
    Vector v1({1.0, 2.0});
    Vector v2({3.0, 4.0});
    
    v1 += v2;
    EXPECT_DOUBLE_EQ(v1[0], 4.0);
    EXPECT_DOUBLE_EQ(v1[1], 6.0);
}

// ============ Matrix Tests ============

TEST(MatrixTest, ConstructorAndSize) {
    Matrix m(3, 4);
    EXPECT_EQ(m.rows(), 3);
    EXPECT_EQ(m.cols(), 4);
}

TEST(MatrixTest, ElementAccess) {
    Matrix m(2, 2);
    m(0, 0) = 1.0;
    m(0, 1) = 2.0;
    m(1, 0) = 3.0;
    m(1, 1) = 4.0;
    
    EXPECT_DOUBLE_EQ(m(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(m(1, 1), 4.0);
}

TEST(MatrixTest, IndexOutOfRange) {
    Matrix m(2, 2);
    EXPECT_THROW(m(5, 5), std::out_of_range);
}

TEST(MatrixTest, Addition) {
    Matrix m1(2, 2, 1.0);
    Matrix m2(2, 2, 2.0);
    Matrix result = m1 + m2;
    
    EXPECT_DOUBLE_EQ(result(0, 0), 3.0);
    EXPECT_DOUBLE_EQ(result(1, 1), 3.0);
}

TEST(MatrixTest, MatrixMultiplication) {
    Matrix m1(2, 3);
    Matrix m2(3, 2);
    
    // Set up m1
    m1(0, 0) = 1; m1(0, 1) = 2; m1(0, 2) = 3;
    m1(1, 0) = 4; m1(1, 1) = 5; m1(1, 2) = 6;
    
    // Set up m2
    m2(0, 0) = 7; m2(0, 1) = 8;
    m2(1, 0) = 9; m2(1, 1) = 10;
    m2(2, 0) = 11; m2(2, 1) = 12;
    
    Matrix result = m1 * m2;
    
    EXPECT_EQ(result.rows(), 2);
    EXPECT_EQ(result.cols(), 2);
    EXPECT_DOUBLE_EQ(result(0, 0), 58.0);  // 1*7 + 2*9 + 3*11
    EXPECT_DOUBLE_EQ(result(0, 1), 64.0);  // 1*8 + 2*10 + 3*12
}

TEST(MatrixTest, MatrixVectorMultiplication) {
    Matrix m(2, 3);
    m(0, 0) = 1; m(0, 1) = 2; m(0, 2) = 3;
    m(1, 0) = 4; m(1, 1) = 5; m(1, 2) = 6;
    
    Vector v({1.0, 2.0, 3.0});
    Vector result = m * v;
    
    EXPECT_EQ(result.size(), 2);
    EXPECT_DOUBLE_EQ(result[0], 14.0);  // 1*1 + 2*2 + 3*3
    EXPECT_DOUBLE_EQ(result[1], 32.0);  // 4*1 + 5*2 + 6*3
}

TEST(MatrixTest, Transpose) {
    Matrix m(2, 3);
    m(0, 0) = 1; m(0, 1) = 2; m(0, 2) = 3;
    m(1, 0) = 4; m(1, 1) = 5; m(1, 2) = 6;
    
    Matrix mt = m.transpose();
    
    EXPECT_EQ(mt.rows(), 3);
    EXPECT_EQ(mt.cols(), 2);
    EXPECT_DOUBLE_EQ(mt(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(mt(2, 1), 6.0);
}

TEST(MatrixTest, Identity) {
    Matrix I = Matrix::identity(3);
    
    EXPECT_DOUBLE_EQ(I(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(I(1, 1), 1.0);
    EXPECT_DOUBLE_EQ(I(2, 2), 1.0);
    EXPECT_DOUBLE_EQ(I(0, 1), 0.0);
}

// ============ MathOperators Tests ============

TEST(MathOperatorsTest, LinearOperator) {
    Matrix m(2, 2);
    m(0, 0) = 2; m(0, 1) = 0;
    m(1, 0) = 0; m(1, 1) = 3;
    
    LinearOperator op(m);
    Vector input({1.0, 1.0});
    Vector result = op.apply(input);
    
    EXPECT_DOUBLE_EQ(result[0], 2.0);
    EXPECT_DOUBLE_EQ(result[1], 3.0);
}

TEST(MathOperatorsTest, NonlinearOperator) {
    auto func = [](const Vector& v) {
        Vector result(v.size());
        for (size_t i = 0; i < v.size(); ++i) {
            result[i] = v[i] * v[i];
        }
        return result;
    };
    
    NonlinearOperator op(func, 2);
    Vector input({2.0, 3.0});
    Vector result = op.apply(input);
    
    EXPECT_DOUBLE_EQ(result[0], 4.0);
    EXPECT_DOUBLE_EQ(result[1], 9.0);
}

TEST(MathOperatorsTest, CompositeOperator) {
    Matrix m(2, 2);
    m(0, 0) = 2; m(0, 1) = 0;
    m(1, 0) = 0; m(1, 1) = 2;
    
    auto func = [](const Vector& v) {
        Vector result(v.size());
        for (size_t i = 0; i < v.size(); ++i) {
            result[i] = v[i] + 1.0;
        }
        return result;
    };
    
    CompositeOperator comp;
    comp.addOperator(std::make_unique<LinearOperator>(m));
    comp.addOperator(std::make_unique<NonlinearOperator>(func, 2));
    
    Vector input({1.0, 1.0});
    Vector result = comp.apply(input);
    
    EXPECT_DOUBLE_EQ(result[0], 3.0);  // (1*2) + 1
    EXPECT_DOUBLE_EQ(result[1], 3.0);  // (1*2) + 1
}
