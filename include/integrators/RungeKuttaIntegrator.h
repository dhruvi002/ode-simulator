#ifndef RUNGE_KUTTA_INTEGRATOR_H
#define RUNGE_KUTTA_INTEGRATOR_H

#include "integrators/Integrator.h"

namespace Integration {

// Concrete Strategy: Runge-Kutta 4th order (RK4)
class RungeKuttaIntegrator : public Integrator {
public:
    RungeKuttaIntegrator() = default;
    ~RungeKuttaIntegrator() override = default;
    
    Math::Vector step(
        const ODEFunction& f,
        double t,
        const Math::Vector& y,
        double dt
    ) const override;
    
    std::unique_ptr<Integrator> clone() const override;
    std::string getName() const override { return "Runge-Kutta 4"; }
    int getOrder() const override { return 4; }
};

} // namespace Integration

#endif // RUNGE_KUTTA_INTEGRATOR_H
