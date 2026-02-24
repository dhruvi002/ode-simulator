#ifndef CONVERGENCE_CHECKER_H
#define CONVERGENCE_CHECKER_H

#include "math/Vector.h"
#include <vector>
#include <string>

namespace Utils {

struct ConvergenceResult {
    bool converged;
    bool diverged;
    bool stiff_detected;
    bool oscillating;
    std::string message;
    
    ConvergenceResult() 
        : converged(false), diverged(false), 
          stiff_detected(false), oscillating(false) {}
};

class ConvergenceChecker {
private:
    double tolerance_;
    double max_value_;
    size_t max_history_;
    std::vector<double> norm_history_;
    
    bool checkDivergence(double norm) const;
    bool checkStiffness(const std::vector<double>& recent_norms) const;
    bool checkOscillation(const std::vector<double>& recent_norms) const;

public:
    explicit ConvergenceChecker(
        double tolerance = 1e-6,
        double max_value = 1e10,
        size_t max_history = 20
    );

    // Check convergence for a new state
    ConvergenceResult check(const Math::Vector& state);
    
    // Reset the checker
    void reset();
    
    // Get the norm history
    const std::vector<double>& getHistory() const { return norm_history_; }
};

} // namespace Utils

#endif // CONVERGENCE_CHECKER_H
