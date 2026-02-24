#include <gtest/gtest.h>
#include "integrators/EulerIntegrator.h"
#include "integrators/RungeKuttaIntegrator.h"
#include <cmath>

using namespace Integration;
using namespace Math;

// Test ODE: dy/dt = -y (exponential decay, exact solution: y = y0 * exp(-t))
Vector exponentialDecay(double t, const Vector& y) {
    Vector result(y.size());
    for (size_t i = 0; i < y.size(); ++i) {
        result[i] = -y[i];
    }
    return result;
}

// Test ODE: dy/dt = y (exponential growth)
Vector exponentialGrowth(double t, const Vector& y) {
    Vector result(y.size());
    for (size_t i = 0; i < y.size(); ++i) {
        result[i] = y[i];
    }
    return result;
}

// Test ODE: Simple harmonic oscillator
// y[0] = position, y[1] = velocity
// dy[0]/dt = y[1], dy[1]/dt = -y[0]
Vector harmonicOscillator(double t, const Vector& y) {
    Vector result(2);
    result[0] = y[1];
    result[1] = -y[0];
    return result;
}

// ============ Euler Integrator Tests ============

TEST(EulerIntegratorTest, BasicProperties) {
    EulerIntegrator euler;
    EXPECT_EQ(euler.getName(), "Euler");
    EXPECT_EQ(euler.getOrder(), 1);
}

TEST(EulerIntegratorTest, SingleStepDecay) {
    EulerIntegrator euler;
    Vector y0({1.0});
    double t = 0.0;
    double dt = 0.1;
    
    Vector y1 = euler.step(exponentialDecay, t, y0, dt);
    
    // Euler: y1 = y0 + dt * f(t0, y0) = 1.0 + 0.1 * (-1.0) = 0.9
    EXPECT_NEAR(y1[0], 0.9, 1e-10);
}

TEST(EulerIntegratorTest, ExponentialDecayConvergence) {
    EulerIntegrator euler;
    Vector y({1.0});
    double t = 0.0;
    double t_final = 1.0;
    double dt = 0.01;
    
    // Integrate to t=1
    while (t < t_final) {
        y = euler.step(exponentialDecay, t, y, dt);
        t += dt;
    }
    
    // Exact solution at t=1: exp(-1) ≈ 0.3679
    // Euler will have some error due to first-order accuracy
    EXPECT_NEAR(y[0], std::exp(-1.0), 0.01);
}

TEST(EulerIntegratorTest, MultiDimensional) {
    EulerIntegrator euler;
    Vector y({1.0, 0.0});  // Initial position and velocity
    double t = 0.0;
    double dt = 0.01;
    
    Vector y1 = euler.step(harmonicOscillator, t, y, dt);
    
    // Should get reasonable values
    EXPECT_NE(y1[0], y[0]);
    EXPECT_NE(y1[1], y[1]);
}

TEST(EulerIntegratorTest, Clone) {
    EulerIntegrator euler;
    auto clone = euler.clone();
    
    EXPECT_EQ(clone->getName(), "Euler");
    EXPECT_EQ(clone->getOrder(), 1);
}

TEST(EulerIntegratorTest, ZeroTimeStep) {
    EulerIntegrator euler;
    Vector y({1.0});
    double t = 0.0;
    double dt = 0.0;
    
    Vector y1 = euler.step(exponentialDecay, t, y, dt);
    
    // With dt=0, result should be unchanged
    EXPECT_DOUBLE_EQ(y1[0], y[0]);
}

// ============ Runge-Kutta Integrator Tests ============

TEST(RungeKuttaIntegratorTest, BasicProperties) {
    RungeKuttaIntegrator rk4;
    EXPECT_EQ(rk4.getName(), "Runge-Kutta 4");
    EXPECT_EQ(rk4.getOrder(), 4);
}

TEST(RungeKuttaIntegratorTest, SingleStepDecay) {
    RungeKuttaIntegrator rk4;
    Vector y0({1.0});
    double t = 0.0;
    double dt = 0.1;
    
    Vector y1 = rk4.step(exponentialDecay, t, y0, dt);
    
    // RK4 should be more accurate than Euler
    // Exact: exp(-0.1) ≈ 0.90484
    EXPECT_NEAR(y1[0], std::exp(-0.1), 1e-6);
}

TEST(RungeKuttaIntegratorTest, ExponentialDecayAccuracy) {
    RungeKuttaIntegrator rk4;
    Vector y({1.0});
    double t = 0.0;
    double t_final = 1.0;
    double dt = 0.1;  // Much larger step than Euler test
    
    while (t < t_final) {
        y = rk4.step(exponentialDecay, t, y, dt);
        t += dt;
    }
    
    // RK4 should be very accurate even with larger steps
    EXPECT_NEAR(y[0], std::exp(-1.0), 1e-5);
}

TEST(RungeKuttaIntegratorTest, HarmonicOscillator) {
    RungeKuttaIntegrator rk4;
    Vector y({1.0, 0.0});  // Initial: x=1, v=0
    double t = 0.0;
    double t_final = 2.0 * M_PI;  // One complete period
    double dt = 0.1;
    
    while (t < t_final) {
        y = rk4.step(harmonicOscillator, t, y, dt);
        t += dt;
    }
    
    // After one period, should return close to initial state
    EXPECT_NEAR(y[0], 1.0, 0.01);
    EXPECT_NEAR(y[1], 0.0, 0.01);
}

TEST(RungeKuttaIntegratorTest, Clone) {
    RungeKuttaIntegrator rk4;
    auto clone = rk4.clone();
    
    EXPECT_EQ(clone->getName(), "Runge-Kutta 4");
    EXPECT_EQ(clone->getOrder(), 4);
}

TEST(RungeKuttaIntegratorTest, ComparisonWithEuler) {
    EulerIntegrator euler;
    RungeKuttaIntegrator rk4;
    
    Vector y_euler({1.0});
    Vector y_rk4({1.0});
    double t = 0.0;
    double dt = 0.1;
    
    y_euler = euler.step(exponentialDecay, t, y_euler, dt);
    y_rk4 = rk4.step(exponentialDecay, t, y_rk4, dt);
    
    double exact = std::exp(-0.1);
    double error_euler = std::abs(y_euler[0] - exact);
    double error_rk4 = std::abs(y_rk4[0] - exact);
    
    // RK4 should be more accurate
    EXPECT_LT(error_rk4, error_euler);
}

// ============ Edge Case Tests ============

TEST(IntegrationEdgeCases, NegativeTimeStep) {
    EulerIntegrator euler;
    Vector y({1.0});
    double t = 1.0;
    double dt = -0.1;  // Backward integration
    
    Vector y1 = euler.step(exponentialDecay, t, y, dt);
    
    // Should work with negative dt (backward in time)
    EXPECT_NE(y1[0], y[0]);
}

TEST(IntegrationEdgeCases, VerySmallTimeStep) {
    RungeKuttaIntegrator rk4;
    Vector y({1.0});
    double t = 0.0;
    double dt = 1e-10;
    
    Vector y1 = rk4.step(exponentialDecay, t, y, dt);
    
    // With very small dt, change should be tiny but nonzero
    EXPECT_NEAR(y1[0], y[0], 1e-9);
    EXPECT_NE(y1[0], y[0]);
}

TEST(IntegrationEdgeCases, LargeTimeStep) {
    EulerIntegrator euler;
    Vector y({1.0});
    double t = 0.0;
    double dt = 10.0;  // Very large step
    
    Vector y1 = euler.step(exponentialDecay, t, y, dt);
    
    // Should complete without crashing, though accuracy will be poor
    EXPECT_NO_THROW(y1[0]);
}

TEST(IntegrationEdgeCases, StiffEquation) {
    // Stiff ODE: dy/dt = -1000*y
    auto stiffODE = [](double t, const Vector& y) {
        Vector result(y.size());
        for (size_t i = 0; i < y.size(); ++i) {
            result[i] = -1000.0 * y[i];
        }
        return result;
    };
    
    RungeKuttaIntegrator rk4;
    Vector y({1.0});
    double t = 0.0;
    double dt = 0.001;  // Small step needed for stability
    
    // Should handle stiff equation with small enough dt
    EXPECT_NO_THROW(rk4.step(stiffODE, t, y, dt));
}
