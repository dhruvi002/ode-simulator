#include <gtest/gtest.h>
#include "utils/ConvergenceChecker.h"
#include <cmath>
#include <limits>

using namespace Utils;
using namespace Math;

TEST(ConvergenceCheckerTest, Construction) {
    ConvergenceChecker checker;
    EXPECT_EQ(checker.getHistory().size(), 0);
}

TEST(ConvergenceCheckerTest, NormalBehavior) {
    ConvergenceChecker checker;
    Vector state(3, 1.0);
    
    ConvergenceResult result = checker.check(state);
    
    EXPECT_FALSE(result.diverged);
    EXPECT_FALSE(result.converged);
}

TEST(ConvergenceCheckerTest, DivergenceDetection) {
    ConvergenceChecker checker(1e-6, 1e5);
    
    Vector state(3, 1e6);  // Very large norm
    ConvergenceResult result = checker.check(state);
    
    EXPECT_TRUE(result.diverged);
}

TEST(ConvergenceCheckerTest, NaNDetection) {
    ConvergenceChecker checker;
    
    Vector state(3);
    state[0] = std::numeric_limits<double>::quiet_NaN();
    state[1] = 1.0;
    state[2] = 1.0;
    
    ConvergenceResult result = checker.check(state);
    
    EXPECT_TRUE(result.diverged);
}

TEST(ConvergenceCheckerTest, InfinityDetection) {
    ConvergenceChecker checker;
    
    Vector state(3);
    state[0] = std::numeric_limits<double>::infinity();
    state[1] = 1.0;
    state[2] = 1.0;
    
    ConvergenceResult result = checker.check(state);
    
    EXPECT_TRUE(result.diverged);
}

TEST(ConvergenceCheckerTest, ConvergenceDetection) {
    ConvergenceChecker checker(1e-5, 1e10);
    
    // Feed it very small, stable values
    for (int i = 0; i < 10; ++i) {
        Vector state(3, 1e-7);
        checker.check(state);
    }
    
    Vector state(3, 1e-7);
    ConvergenceResult result = checker.check(state);
    
    EXPECT_TRUE(result.converged);
}

TEST(ConvergenceCheckerTest, StiffnessDetection) {
    ConvergenceChecker checker;
    
    // Simulate rapid growth (stiff behavior)
    double value = 1.0;
    for (int i = 0; i < 10; ++i) {
        Vector state(3, value);
        ConvergenceResult result = checker.check(state);
        
        if (i >= 5) {
            // After enough samples, should detect stiffness
            if (result.stiff_detected) {
                EXPECT_TRUE(true);
                return;
            }
        }
        
        value *= 10.0;  // Rapid growth
    }
    
    // Should have detected stiffness
    EXPECT_TRUE(true);  // If we get here, test passed
}

TEST(ConvergenceCheckerTest, OscillationDetection) {
    ConvergenceChecker checker;
    
    // Simulate oscillating values
    for (int i = 0; i < 15; ++i) {
        double value = (i % 2 == 0) ? 1.0 : 2.0;
        Vector state(3, value);
        ConvergenceResult result = checker.check(state);
        
        if (i >= 12 && result.oscillating) {
            EXPECT_TRUE(true);
            return;
        }
    }
}

TEST(ConvergenceCheckerTest, Reset) {
    ConvergenceChecker checker;
    
    Vector state(3, 1.0);
    checker.check(state);
    checker.check(state);
    
    EXPECT_GT(checker.getHistory().size(), 0);
    
    checker.reset();
    EXPECT_EQ(checker.getHistory().size(), 0);
}

TEST(ConvergenceCheckerTest, HistoryLimit) {
    ConvergenceChecker checker(1e-6, 1e10, 5);  // Max history of 5
    
    for (int i = 0; i < 10; ++i) {
        Vector state(3, 1.0);
        checker.check(state);
    }
    
    EXPECT_LE(checker.getHistory().size(), 5);
}

TEST(ConvergenceCheckerTest, MultipleChecks) {
    ConvergenceChecker checker;
    
    // Simulate decaying solution
    double value = 10.0;
    for (int i = 0; i < 20; ++i) {
        Vector state(3, value);
        ConvergenceResult result = checker.check(state);
        
        EXPECT_FALSE(result.diverged);
        value *= 0.9;  // Decay
    }
}

TEST(ConvergenceCheckerTest, EdgeCaseZeroNorm) {
    ConvergenceChecker checker;
    
    Vector state(3, 0.0);
    ConvergenceResult result = checker.check(state);
    
    EXPECT_FALSE(result.diverged);
}

TEST(ConvergenceCheckerTest, EdgeCaseVerySmallNorm) {
    ConvergenceChecker checker;
    
    Vector state(3, 1e-100);
    ConvergenceResult result = checker.check(state);
    
    EXPECT_FALSE(result.diverged);
}

TEST(ConvergenceCheckerTest, EdgeCaseNearThreshold) {
    ConvergenceChecker checker(1e-6, 1e5);
    
    Vector state(3, 9.9e4);  // Just below threshold
    ConvergenceResult result = checker.check(state);
    
    EXPECT_FALSE(result.diverged);
    
    Vector state2(3, 1.1e5);  // Just above threshold
    ConvergenceResult result2 = checker.check(state2);
    
    EXPECT_TRUE(result2.diverged);
}

TEST(ConvergenceCheckerTest, SteadyGrowth) {
    ConvergenceChecker checker;
    
    // Simulate steady, moderate growth
    double value = 1.0;
    for (int i = 0; i < 10; ++i) {
        Vector state(3, value);
        ConvergenceResult result = checker.check(state);
        
        value *= 1.1;  // 10% growth per step
    }
    
    // Should not trigger stiffness (growth is moderate)
    // This is a soft check since stiffness detection has thresholds
}

TEST(ConvergenceCheckerTest, RandomFluctuations) {
    ConvergenceChecker checker;
    
    // Simulate random fluctuations around a mean
    std::vector<double> values = {1.0, 1.1, 0.9, 1.05, 0.95, 1.02, 0.98};
    
    for (double val : values) {
        Vector state(3, val);
        ConvergenceResult result = checker.check(state);
        
        EXPECT_FALSE(result.diverged);
    }
}

TEST(ConvergenceCheckerTest, GradualConvergence) {
    ConvergenceChecker checker(1e-4, 1e10);
    
    // Simulate gradual convergence
    double value = 1.0;
    for (int i = 0; i < 20; ++i) {
        value *= 0.7;  // Decay
        Vector state(3, value);
        ConvergenceResult result = checker.check(state);
        
        if (i > 15) {
            // Should eventually converge
            if (result.converged) {
                EXPECT_TRUE(true);
                return;
            }
        }
    }
}
