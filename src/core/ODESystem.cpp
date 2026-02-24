#include "core/ODESystem.h"

namespace Core {

ODESystem::ODESystem(
    Integration::ODEFunction func,
    const Math::Vector& initial_conditions,
    double t0,
    const std::string& name
) : func_(std::move(func)),
    initial_conditions_(initial_conditions),
    t0_(t0),
    name_(name) {
    
    if (initial_conditions.size() == 0) {
        throw std::invalid_argument("Initial conditions cannot be empty");
    }
}

Math::Vector ODESystem::evaluate(double t, const Math::Vector& y) const {
    if (y.size() != initial_conditions_.size()) {
        throw std::invalid_argument(
            "State vector size does not match system dimension"
        );
    }
    return func_(t, y);
}

} // namespace Core
