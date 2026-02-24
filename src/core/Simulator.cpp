#include "core/Simulator.h"
#include <cmath>
#include <iostream>

namespace Core {

Simulator::Simulator(
    std::unique_ptr<Integration::Integrator> integrator,
    std::shared_ptr<ODESystem> system,
    double dt,
    double t_final
) : integrator_(std::move(integrator)),
    system_(std::move(system)),
    dt_(dt),
    t_final_(t_final),
    check_convergence_(true) {
    
    if (!integrator_) {
        throw std::invalid_argument("Integrator cannot be null");
    }
    if (!system_) {
        throw std::invalid_argument("ODE system cannot be null");
    }
    if (dt_ <= 0) {
        throw std::invalid_argument("Time step must be positive");
    }
    if (t_final_ <= system_->getInitialTime()) {
        throw std::invalid_argument("Final time must be greater than initial time");
    }
}

void Simulator::setIntegrator(std::unique_ptr<Integration::Integrator> integrator) {
    if (!integrator) {
        throw std::invalid_argument("Integrator cannot be null");
    }
    integrator_ = std::move(integrator);
}

SimulationResult Simulator::solve() {
    SimulationResult result;
    result.success = false;
    result.steps_taken = 0;
    
    // Initialize
    double t = system_->getInitialTime();
    Math::Vector y = system_->getInitialConditions();
    
    // Store initial state
    result.time.push_back(t);
    result.states.push_back(y);
    
    // Reset convergence checker
    convergence_checker_.reset();
    
    // Main integration loop
    size_t max_steps = static_cast<size_t>((t_final_ - t) / dt_) + 1000;
    
    while (t < t_final_ && result.steps_taken < max_steps) {
        // Adjust last step if needed
        double step_size = dt_;
        if (t + step_size > t_final_) {
            step_size = t_final_ - t;
        }
        
        // Perform integration step
        try {
            Math::Vector y_new = integrator_->step(
                system_->getFunction(),
                t,
                y,
                step_size
            );
            
            // Check for convergence issues
            if (check_convergence_) {
                auto conv_result = convergence_checker_.check(y_new);
                
                if (conv_result.diverged) {
                    result.success = false;
                    result.message = "Solution diverged: " + conv_result.message;
                    return result;
                }
                
                if (conv_result.stiff_detected) {
                    std::cerr << "Warning: Stiffness detected at t=" << t << std::endl;
                }
                
                if (conv_result.oscillating) {
                    std::cerr << "Warning: Oscillatory behavior at t=" << t << std::endl;
                }
            }
            
            // Update state
            t += step_size;
            y = y_new;
            
            // Store result
            result.time.push_back(t);
            result.states.push_back(y);
            result.steps_taken++;
            
        } catch (const std::exception& e) {
            result.success = false;
            result.message = "Integration failed: " + std::string(e.what());
            return result;
        }
    }
    
    if (result.steps_taken >= max_steps) {
        result.success = false;
        result.message = "Maximum number of steps exceeded";
    } else {
        result.success = true;
        result.message = "Integration completed successfully";
    }
    
    return result;
}

std::string Simulator::getIntegratorName() const {
    return integrator_->getName();
}

} // namespace Core
