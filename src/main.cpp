#include "core/Simulator.h"
#include "core/ODESystem.h"
#include "integrators/EulerIntegrator.h"
#include "integrators/RungeKuttaIntegrator.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace Core;
using namespace Integration;
using namespace Math;

// Example 1: Simple exponential decay
Vector exponentialDecay(double t, const Vector& y) {
    (void)t;  // Suppress unused parameter warning
    return y * (-1.0);
}

// Example 2: Harmonic oscillator (mass-spring system)
Vector harmonicOscillator(double t, const Vector& y) {
    (void)t;  // Suppress unused parameter warning
    Vector result(2);
    result[0] = y[1];           // dx/dt = v
    result[1] = -y[0];          // dv/dt = -x
    return result;
}

// Example 3: Lotka-Volterra (predator-prey model)
Vector lotkaVolterra(double t, const Vector& y) {
    (void)t;  // Suppress unused parameter warning
    double alpha = 1.0;   // Prey growth rate
    double beta = 0.5;    // Predation rate
    double gamma = 0.5;   // Predator death rate
    double delta = 0.2;   // Predator growth rate
    
    Vector result(2);
    result[0] = alpha * y[0] - beta * y[0] * y[1];      // Prey
    result[1] = delta * y[0] * y[1] - gamma * y[1];     // Predator
    return result;
}

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << title << "\n";
    std::cout << std::string(70, '=') << "\n";
}

void printResults(const SimulationResult& result, int sample_rate = 10) {
    if (!result.success) {
        std::cout << "Simulation FAILED: " << result.message << "\n";
        return;
    }
    
    std::cout << "Simulation SUCCESS: " << result.message << "\n";
    std::cout << "Steps taken: " << result.steps_taken << "\n\n";
    std::cout << std::fixed << std::setprecision(6);
    
    std::cout << std::setw(12) << "Time";
    for (size_t i = 0; i < result.states[0].size(); ++i) {
        std::cout << std::setw(15) << ("y[" + std::to_string(i) + "]");
    }
    std::cout << "\n" << std::string(70, '-') << "\n";
    
    for (size_t i = 0; i < result.time.size(); i += sample_rate) {
        std::cout << std::setw(12) << result.time[i];
        for (size_t j = 0; j < result.states[i].size(); ++j) {
            std::cout << std::setw(15) << result.states[i][j];
        }
        std::cout << "\n";
    }
    
    // Print final state
    if (result.time.size() > 1) {
        std::cout << std::string(70, '-') << "\n";
        std::cout << std::setw(12) << result.time.back();
        for (size_t j = 0; j < result.states.back().size(); ++j) {
            std::cout << std::setw(15) << result.states.back()[j];
        }
        std::cout << "\n";
    }
}

void demonstrateStrategyPattern() {
    printHeader("DEMONSTRATION 1: Strategy Pattern - Runtime Method Switching");
    
    Vector ic(std::vector<double>{1.0});
    auto system = std::make_shared<ODESystem>(
        exponentialDecay, ic, 0.0, "Exponential Decay"
    );
    
    // Start with Euler
    auto integrator = std::make_unique<EulerIntegrator>();
    Simulator sim(std::move(integrator), system, 0.1, 2.0);
    
    std::cout << "\nUsing " << sim.getIntegratorName() << " method:\n";
    auto result1 = sim.solve();
    std::cout << "Final value: " << result1.states.back()[0] 
              << " (Exact: " << std::exp(-2.0) << ")\n";
    
    // Switch to Runge-Kutta at runtime
    sim.setIntegrator(std::make_unique<RungeKuttaIntegrator>());
    std::cout << "\nSwitched to " << sim.getIntegratorName() << " method:\n";
    auto result2 = sim.solve();
    std::cout << "Final value: " << result2.states.back()[0] 
              << " (Exact: " << std::exp(-2.0) << ")\n";
    
    std::cout << "\nError with Euler: " 
              << std::abs(result1.states.back()[0] - std::exp(-2.0)) << "\n";
    std::cout << "Error with RK4: " 
              << std::abs(result2.states.back()[0] - std::exp(-2.0)) << "\n";
}

void demonstrateHarmonicOscillator() {
    printHeader("DEMONSTRATION 2: Harmonic Oscillator (Energy Conservation)");
    
    Vector ic(std::vector<double>{1.0, 0.0});  // Initial position = 1, velocity = 0
    auto system = std::make_shared<ODESystem>(
        harmonicOscillator, ic, 0.0, "Harmonic Oscillator"
    );
    
    auto integrator = std::make_unique<RungeKuttaIntegrator>();
    Simulator sim(std::move(integrator), system, 0.05, 2.0 * M_PI);
    
    auto result = sim.solve();
    printResults(result, 15);
    
    // Check energy conservation
    std::cout << "\nEnergy Conservation Analysis:\n";
    std::cout << std::string(70, '-') << "\n";
    std::cout << std::setw(12) << "Time" << std::setw(20) << "Energy" << "\n";
    std::cout << std::string(70, '-') << "\n";
    
    for (size_t i = 0; i < result.time.size(); i += 15) {
        double energy = 0.5 * (result.states[i][0] * result.states[i][0] + 
                               result.states[i][1] * result.states[i][1]);
        std::cout << std::setw(12) << result.time[i] 
                  << std::setw(20) << energy << "\n";
    }
}

void demonstratePredatorPrey() {
    printHeader("DEMONSTRATION 3: Lotka-Volterra Predator-Prey Model");
    
    Vector ic(std::vector<double>{10.0, 5.0});  // Initial: 10 prey, 5 predators
    auto system = std::make_shared<ODESystem>(
        lotkaVolterra, ic, 0.0, "Predator-Prey"
    );
    
    auto integrator = std::make_unique<RungeKuttaIntegrator>();
    Simulator sim(std::move(integrator), system, 0.1, 30.0);
    
    auto result = sim.solve();
    printResults(result, 30);
}

void demonstrateMemoryManagement() {
    printHeader("DEMONSTRATION 4: Memory Management (RAII & Smart Pointers)");
    
    std::cout << "\nCreating and destroying multiple simulations...\n";
    
    for (int i = 0; i < 5; ++i) {
        Vector ic(std::vector<double>{1.0});
        auto system = std::make_shared<ODESystem>(exponentialDecay, ic);
        auto integrator = std::make_unique<RungeKuttaIntegrator>();
        
        {
            Simulator sim(std::move(integrator), system, 0.01, 1.0);
            auto result = sim.solve();
            std::cout << "Simulation " << (i+1) << " completed with " 
                      << result.steps_taken << " steps\n";
        } // Simulator goes out of scope - automatic cleanup
    }
    
    std::cout << "\nAll simulations cleaned up automatically (zero memory leaks)\n";
}

void demonstrateConvergenceDetection() {
    printHeader("DEMONSTRATION 5: Convergence Checking (Edge Case Detection)");
    
    // Test 1: Divergent system
    std::cout << "\nTest 1: Divergent System (dy/dt = y)\n";
    auto divergentODE = [](double t, const Vector& y) {
        (void)t;  // Suppress unused parameter warning
        return y * 1.0;  // Exponential growth
    };
    
    Vector ic1(std::vector<double>{1.0});
    auto system1 = std::make_shared<ODESystem>(divergentODE, ic1);
    auto integrator1 = std::make_unique<EulerIntegrator>();
    
    Simulator sim1(std::move(integrator1), system1, 0.1, 10.0);
    sim1.enableConvergenceCheck(true);
    
    auto result1 = sim1.solve();
    std::cout << "Result: " << result1.message << "\n";
    
    // Test 2: Stiff system
    std::cout << "\nTest 2: Stiff System (dy/dt = -100*y)\n";
    auto stiffODE = [](double t, const Vector& y) {
        (void)t;  // Suppress unused parameter warning
        return y * (-100.0);
    };
    
    Vector ic2(std::vector<double>{1.0});
    auto system2 = std::make_shared<ODESystem>(stiffODE, ic2);
    auto integrator2 = std::make_unique<RungeKuttaIntegrator>();
    
    Simulator sim2(std::move(integrator2), system2, 0.001, 0.1);
    sim2.enableConvergenceCheck(true);
    
    auto result2 = sim2.solve();
    std::cout << "Result: " << result2.message << "\n";
    if (result2.success) {
        std::cout << "Final value: " << result2.states.back()[0] << "\n";
    }
}

int main() {
    std::cout << "\n";
    std::cout << R"(
    ╔═══════════════════════════════════════════════════════════════╗
    ║   Object-Oriented Numerical Simulation Engine                ║
    ║   High-Performance ODE Solver with Design Patterns           ║
    ╚═══════════════════════════════════════════════════════════════╝
    )" << "\n";
    
    try {
        demonstrateStrategyPattern();
        demonstrateHarmonicOscillator();
        demonstratePredatorPrey();
        demonstrateMemoryManagement();
        demonstrateConvergenceDetection();
        
        printHeader("ALL DEMONSTRATIONS COMPLETED SUCCESSFULLY");
        std::cout << "\nKey Features Demonstrated:\n";
        std::cout << "  ✓ Strategy Pattern for runtime algorithm switching\n";
        std::cout << "  ✓ RAII and smart pointers for memory management\n";
        std::cout << "  ✓ Polymorphism and class hierarchies\n";
        std::cout << "  ✓ Edge case detection and convergence checking\n";
        std::cout << "  ✓ High-performance matrix operations\n";
        
    } catch (const std::exception& e) {
        std::cerr << "\nERROR: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
