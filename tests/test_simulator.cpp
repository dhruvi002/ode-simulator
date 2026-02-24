#include <gtest/gtest.h>
#include "core/Simulator.h"
#include "core/ODESystem.h"
#include "integrators/EulerIntegrator.h"
#include "integrators/RungeKuttaIntegrator.h"
#include <cmath>

using namespace Core;
using namespace Integration;
using namespace Math;

// Test ODE: dy/dt = -y
Vector exponentialDecay(double t, const Vector& y) {
    Vector result(y.size());
    for (size_t i = 0; i < y.size(); ++i) {
        result[i] = -y[i];
    }
    return result;
}

// Divergent ODE: dy/dt = y
Vector exponentialGrowth(double t, const Vector& y) {
    Vector result(y.size());
    for (size_t i = 0; i < y.size(); ++i) {
        result[i] = y[i];
    }
    return result;
}

// Harmonic oscillator
Vector harmonicOscillator(double t, const Vector& y) {
    Vector result(2);
    result[0] = y[1];
    result[1] = -y[0];
    return result;
}

// ============ ODESystem Tests ============

TEST(ODESystemTest, Construction) {
    Vector ic({1.0, 0.0});
    ODESystem sys(harmonicOscillator, ic, 0.0, "Test System");
    
    EXPECT_EQ(sys.getName(), "Test System");
    EXPECT_EQ(sys.getDimension(), 2);
    EXPECT_DOUBLE_EQ(sys.getInitialTime(), 0.0);
}

TEST(ODESystemTest, EmptyInitialConditions) {
    Vector ic(0);
    EXPECT_THROW(
        ODESystem(harmonicOscillator, ic),
        std::invalid_argument
    );
}

TEST(ODESystemTest, Evaluation) {
    Vector ic({1.0});
    ODESystem sys(exponentialDecay, ic);
    
    Vector y({2.0});
    Vector result = sys.evaluate(0.0, y);
    
    EXPECT_DOUBLE_EQ(result[0], -2.0);
}

TEST(ODESystemTest, EvaluationSizeMismatch) {
    Vector ic({1.0, 0.0});
    ODESystem sys(harmonicOscillator, ic);
    
    Vector y({1.0});  // Wrong size
    EXPECT_THROW(sys.evaluate(0.0, y), std::invalid_argument);
}

// ============ Simulator Tests ============

TEST(SimulatorTest, Construction) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    EXPECT_NO_THROW(
        Simulator(std::move(integrator), system, 0.1, 1.0)
    );
}

TEST(SimulatorTest, NullIntegrator) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    
    EXPECT_THROW(
        Simulator(nullptr, system, 0.1, 1.0),
        std::invalid_argument
    );
}

TEST(SimulatorTest, NullSystem) {
    auto integrator = std::make_unique<EulerIntegrator>();
    
    EXPECT_THROW(
        Simulator(std::move(integrator), nullptr, 0.1, 1.0),
        std::invalid_argument
    );
}

TEST(SimulatorTest, InvalidTimeStep) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    EXPECT_THROW(
        Simulator(std::move(integrator), system, -0.1, 1.0),
        std::invalid_argument
    );
}

TEST(SimulatorTest, InvalidFinalTime) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic, 1.0);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    EXPECT_THROW(
        Simulator(std::move(integrator), system, 0.1, 0.5),
        std::invalid_argument
    );
}

TEST(SimulatorTest, BasicSimulation) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.01, 1.0);
    SimulationResult result = sim.solve();
    
    EXPECT_TRUE(result.success);
    EXPECT_GT(result.steps_taken, 0);
    EXPECT_GT(result.time.size(), 0);
    EXPECT_EQ(result.time.size(), result.states.size());
}

TEST(SimulatorTest, FinalStateAccuracy) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<RungeKuttaIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.01, 1.0);
    SimulationResult result = sim.solve();
    
    EXPECT_TRUE(result.success);
    
    // Final state should be close to exp(-1)
    double final_value = result.states.back()[0];
    EXPECT_NEAR(final_value, std::exp(-1.0), 1e-4);
}

TEST(SimulatorTest, RuntimeIntegratorSwitch) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.01, 1.0);
    EXPECT_EQ(sim.getIntegratorName(), "Euler");
    
    // Switch to RK4
    sim.setIntegrator(std::make_unique<RungeKuttaIntegrator>());
    EXPECT_EQ(sim.getIntegratorName(), "Runge-Kutta 4");
}

TEST(SimulatorTest, SetTimeStep) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.1, 1.0);
    sim.setTimeStep(0.01);
    
    SimulationResult result = sim.solve();
    
    // With smaller time step, should take more steps
    EXPECT_GT(result.steps_taken, 50);
}

TEST(SimulatorTest, SetFinalTime) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.1, 1.0);
    sim.setFinalTime(2.0);
    
    SimulationResult result = sim.solve();
    
    EXPECT_TRUE(result.success);
    EXPECT_NEAR(result.time.back(), 2.0, 0.1);
}

TEST(SimulatorTest, HarmonicOscillatorConservation) {
    Vector ic({1.0, 0.0});  // Start at x=1, v=0
    auto system = std::make_shared<ODESystem>(harmonicOscillator, ic);
    auto integrator = std::make_unique<RungeKuttaIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.01, 2.0 * M_PI);
    SimulationResult result = sim.solve();
    
    EXPECT_TRUE(result.success);
    
    // Energy should be approximately conserved
    // E = 0.5 * (v^2 + x^2)
    for (const auto& state : result.states) {
        double energy = 0.5 * (state[0] * state[0] + state[1] * state[1]);
        EXPECT_NEAR(energy, 0.5, 0.1);  // Initial energy is 0.5
    }
}

TEST(SimulatorTest, MultiDimensionalSystem) {
    // 3D system
    auto func = [](double t, const Vector& y) {
        Vector result(3);
        result[0] = -y[0];
        result[1] = -2.0 * y[1];
        result[2] = -3.0 * y[2];
        return result;
    };
    
    Vector ic({1.0, 1.0, 1.0});
    auto system = std::make_shared<ODESystem>(func, ic);
    auto integrator = std::make_unique<RungeKuttaIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.01, 1.0);
    SimulationResult result = sim.solve();
    
    EXPECT_TRUE(result.success);
    EXPECT_EQ(result.states[0].size(), 3);
}

// ============ Convergence and Edge Cases ============

TEST(SimulatorEdgeCases, DivergentSolution) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialGrowth, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.1, 10.0);
    sim.enableConvergenceCheck(true);
    
    SimulationResult result = sim.solve();
    
    // Should detect divergence
    EXPECT_FALSE(result.success);
    EXPECT_TRUE(result.message.find("diverged") != std::string::npos ||
                result.message.find("exceeded") != std::string::npos);
}

TEST(SimulatorEdgeCases, VerySmallTimeStep) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 1e-6, 0.01);
    SimulationResult result = sim.solve();
    
    EXPECT_TRUE(result.success);
    EXPECT_GT(result.steps_taken, 1000);
}

TEST(SimulatorEdgeCases, DisableConvergenceCheck) {
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(exponentialGrowth, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.01, 1.0);
    sim.enableConvergenceCheck(false);
    
    SimulationResult result = sim.solve();
    
    // May complete even though solution grows
    // (depends on whether it exceeds max steps)
    EXPECT_GT(result.steps_taken, 0);
}

TEST(SimulatorEdgeCases, StiffSystem) {
    // Stiff ODE: dy/dt = -100*y
    auto stiffODE = [](double t, const Vector& y) {
        Vector result(y.size());
        for (size_t i = 0; i < y.size(); ++i) {
            result[i] = -100.0 * y[i];
        }
        return result;
    };
    
    Vector ic({1.0});
    auto system = std::make_shared<ODESystem>(stiffODE, ic);
    auto integrator = std::make_unique<RungeKuttaIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.001, 0.1);
    sim.enableConvergenceCheck(true);
    
    SimulationResult result = sim.solve();
    
    // RK4 with small enough dt should handle this
    EXPECT_TRUE(result.success || result.message.find("Stiffness") != std::string::npos);
}

TEST(SimulatorEdgeCases, ZeroInitialCondition) {
    Vector ic({0.0});
    auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
    auto integrator = std::make_unique<EulerIntegrator>();
    
    Simulator sim(std::move(integrator), system, 0.1, 1.0);
    SimulationResult result = sim.solve();
    
    EXPECT_TRUE(result.success);
    
    // Solution should remain zero
    for (const auto& state : result.states) {
        EXPECT_NEAR(state[0], 0.0, 1e-10);
    }
}
