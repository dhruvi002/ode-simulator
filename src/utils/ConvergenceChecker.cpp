#include "utils/ConvergenceChecker.h"
#include <cmath>
#include <algorithm>
#include <numeric>

namespace Utils {

ConvergenceChecker::ConvergenceChecker(
    double tolerance,
    double max_value,
    size_t max_history
) : tolerance_(tolerance),
    max_value_(max_value),
    max_history_(max_history) {}

bool ConvergenceChecker::checkDivergence(double norm) const {
    return std::isnan(norm) || std::isinf(norm) || norm > max_value_;
}

bool ConvergenceChecker::checkStiffness(
    const std::vector<double>& recent_norms
) const {
    if (recent_norms.size() < 5) return false;
    
    // Check for rapid changes in norm (indicator of stiffness)
    double max_ratio = 0.0;
    for (size_t i = 1; i < recent_norms.size(); ++i) {
        if (recent_norms[i-1] > 1e-10) {
            double ratio = std::abs(recent_norms[i] / recent_norms[i-1]);
            max_ratio = std::max(max_ratio, ratio);
        }
    }
    
    return max_ratio > 100.0;
}

bool ConvergenceChecker::checkOscillation(
    const std::vector<double>& recent_norms
) const {
    if (recent_norms.size() < 10) return false;
    
    // Check for oscillatory pattern
    int sign_changes = 0;
    for (size_t i = 2; i < recent_norms.size(); ++i) {
        double diff1 = recent_norms[i-1] - recent_norms[i-2];
        double diff2 = recent_norms[i] - recent_norms[i-1];
        
        if (diff1 * diff2 < 0) {
            sign_changes++;
        }
    }
    
    // If more than 60% are sign changes, it's oscillating
    return sign_changes > 0.6 * (recent_norms.size() - 2);
}

ConvergenceResult ConvergenceChecker::check(const Math::Vector& state) {
    ConvergenceResult result;
    
    double norm = state.norm();
    norm_history_.push_back(norm);
    
    // Keep history bounded
    if (norm_history_.size() > max_history_) {
        norm_history_.erase(norm_history_.begin());
    }
    
    // Check for divergence
    if (checkDivergence(norm)) {
        result.diverged = true;
        result.message = "Solution norm exceeded bounds or became invalid";
        return result;
    }
    
    // Get recent history for analysis
    size_t history_size = std::min(size_t(10), norm_history_.size());
    std::vector<double> recent_norms(
        norm_history_.end() - history_size,
        norm_history_.end()
    );
    
    // Check for stiffness
    if (checkStiffness(recent_norms)) {
        result.stiff_detected = true;
        result.message = "Rapid changes detected (possible stiffness)";
    }
    
    // Check for oscillations
    if (checkOscillation(recent_norms)) {
        result.oscillating = true;
        result.message = "Oscillatory behavior detected";
    }
    
    // Check for convergence
    if (norm_history_.size() >= 5) {
        double avg = std::accumulate(
            recent_norms.begin(),
            recent_norms.end(),
            0.0
        ) / recent_norms.size();
        
        bool all_close = true;
        for (double n : recent_norms) {
            if (std::abs(n - avg) > tolerance_ * std::max(1.0, avg)) {
                all_close = false;
                break;
            }
        }
        
        if (all_close && avg < tolerance_) {
            result.converged = true;
            result.message = "Solution converged to steady state";
        }
    }
    
    return result;
}

void ConvergenceChecker::reset() {
    norm_history_.clear();
}

} // namespace Utils
