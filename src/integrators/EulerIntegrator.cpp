#include "integrators/EulerIntegrator.h"

namespace Integration {

Math::Vector EulerIntegrator::step(
    const ODEFunction& f,
    double t,
    const Math::Vector& y,
    double dt
) const {
    // Euler's method: y_{n+1} = y_n + dt * f(t_n, y_n)
    Math::Vector k1 = f(t, y);
    return y + k1 * dt;
}

std::unique_ptr<Integrator> EulerIntegrator::clone() const {
    return std::make_unique<EulerIntegrator>();
}

} // namespace Integration
