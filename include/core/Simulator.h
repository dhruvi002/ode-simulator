#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "core/ODESystem.h"
#include "integrators/Integrator.h"
#include "utils/ConvergenceChecker.h"
#include <memory>
#include <vector>

namespace Core {

struct SimulationResult {
    std::vector<double> time;
    std::vector<Math::Vector> states;
    bool success;
    std::string message;
    size_t steps_taken;
};

class Simulator {
private:
    std::unique_ptr<Integration::Integrator> integrator_;
    std::shared_ptr<ODESystem> system_;
    Utils::ConvergenceChecker convergence_checker_;
    
    double dt_;
    double t_final_;
    bool check_convergence_;

public:
    // Constructor with integrator injection (demonstrates dependency injection)
    Simulator(
        std::unique_ptr<Integration::Integrator> integrator,
        std::shared_ptr<ODESystem> system,
        double dt,
        double t_final
    );

    // Runtime strategy switching (demonstrates Strategy Pattern)
    void setIntegrator(std::unique_ptr<Integration::Integrator> integrator);
    
    // Set time step
    void setTimeStep(double dt) { dt_ = dt; }
    
    // Set final time
    void setFinalTime(double t_final) { t_final_ = t_final; }
    
    // Enable/disable convergence checking
    void enableConvergenceCheck(bool enable) { check_convergence_ = enable; }
    
    // Run the simulation
    SimulationResult solve();
    
    // Get current integrator name
    std::string getIntegratorName() const;
};

} // namespace Core

#endif // SIMULATOR_H
