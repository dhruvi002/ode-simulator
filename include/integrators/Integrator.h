#ifndef INTEGRATOR_H
#define INTEGRATOR_H

#include "math/Vector.h"
#include <functional>
#include <memory>

namespace Integration {

// Function type for ODE: dy/dt = f(t, y)
using ODEFunction = std::function<Math::Vector(double, const Math::Vector&)>;

// Strategy Pattern: Abstract base class for integration methods
class Integrator {
public:
    virtual ~Integrator() = default;
    
    // Pure virtual function - each strategy implements its own algorithm
    virtual Math::Vector step(
        const ODEFunction& f,
        double t,
        const Math::Vector& y,
        double dt
    ) const = 0;
    
    // Clone pattern for copying
    virtual std::unique_ptr<Integrator> clone() const = 0;
    
    // Get method name (for reporting/debugging)
    virtual std::string getName() const = 0;
    
    // Get order of accuracy
    virtual int getOrder() const = 0;
};

} // namespace Integration

#endif // INTEGRATOR_H
