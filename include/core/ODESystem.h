#ifndef ODE_SYSTEM_H
#define ODE_SYSTEM_H

#include "math/Vector.h"
#include "integrators/Integrator.h"
#include <functional>
#include <string>

namespace Core {

// Encapsulates an ODE system: dy/dt = f(t, y)
class ODESystem {
private:
    Integration::ODEFunction func_;
    Math::Vector initial_conditions_;
    double t0_;
    std::string name_;

public:
    ODESystem(
        Integration::ODEFunction func,
        const Math::Vector& initial_conditions,
        double t0 = 0.0,
        const std::string& name = "ODE System"
    );

    // Getters
    const Integration::ODEFunction& getFunction() const { return func_; }
    const Math::Vector& getInitialConditions() const { return initial_conditions_; }
    double getInitialTime() const { return t0_; }
    const std::string& getName() const { return name_; }
    size_t getDimension() const { return initial_conditions_.size(); }

    // Evaluate the ODE at a given state
    Math::Vector evaluate(double t, const Math::Vector& y) const;
};

} // namespace Core

#endif // ODE_SYSTEM_H
