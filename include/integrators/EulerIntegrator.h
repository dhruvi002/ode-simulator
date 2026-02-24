#ifndef EULER_INTEGRATOR_H
#define EULER_INTEGRATOR_H

#include "integrators/Integrator.h"

namespace Integration {

// Concrete Strategy: Euler's method (1st order)
class EulerIntegrator : public Integrator {
public:
    EulerIntegrator() = default;
    ~EulerIntegrator() override = default;
    
    Math::Vector step(
        const ODEFunction& f,
        double t,
        const Math::Vector& y,
        double dt
    ) const override;
    
    std::unique_ptr<Integrator> clone() const override;
    std::string getName() const override { return "Euler"; }
    int getOrder() const override { return 1; }
};

} // namespace Integration

#endif // EULER_INTEGRATOR_H
