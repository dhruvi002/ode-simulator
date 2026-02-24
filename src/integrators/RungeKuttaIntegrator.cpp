#include "integrators/RungeKuttaIntegrator.h"

namespace Integration {

Math::Vector RungeKuttaIntegrator::step(
    const ODEFunction& f,
    double t,
    const Math::Vector& y,
    double dt
) const {
    // Classical RK4 method
    // k1 = f(t, y)
    // k2 = f(t + dt/2, y + dt*k1/2)
    // k3 = f(t + dt/2, y + dt*k2/2)
    // k4 = f(t + dt, y + dt*k3)
    // y_{n+1} = y_n + (dt/6) * (k1 + 2*k2 + 2*k3 + k4)
    
    Math::Vector k1 = f(t, y);
    Math::Vector k2 = f(t + dt * 0.5, y + k1 * (dt * 0.5));
    Math::Vector k3 = f(t + dt * 0.5, y + k2 * (dt * 0.5));
    Math::Vector k4 = f(t + dt, y + k3 * dt);
    
    return y + (k1 + k2 * 2.0 + k3 * 2.0 + k4) * (dt / 6.0);
}

std::unique_ptr<Integrator> RungeKuttaIntegrator::clone() const {
    return std::make_unique<RungeKuttaIntegrator>();
}

} // namespace Integration
