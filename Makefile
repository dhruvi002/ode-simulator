# Makefile for ODE Simulator
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -I./include
LDFLAGS = 

# Source files
MATH_SRCS = src/math/Vector.cpp src/math/Matrix.cpp src/math/MathOperators.cpp
INTEGRATOR_SRCS = src/integrators/EulerIntegrator.cpp src/integrators/RungeKuttaIntegrator.cpp
CORE_SRCS = src/core/ODESystem.cpp src/core/Simulator.cpp
UTIL_SRCS = src/utils/ConvergenceChecker.cpp

ALL_SRCS = $(MATH_SRCS) $(INTEGRATOR_SRCS) $(CORE_SRCS) $(UTIL_SRCS)
ALL_OBJS = $(ALL_SRCS:.cpp=.o)

# Main executable
MAIN_SRC = src/main.cpp
MAIN_OBJ = $(MAIN_SRC:.cpp=.o)

# Test files
TEST_SRCS = tests/test_math.cpp tests/test_integrators.cpp tests/test_simulator.cpp tests/test_convergence.cpp
TEST_OBJS = $(TEST_SRCS:.cpp=.o)

# Executables
MAIN_EXEC = ode_simulator
TEST_EXEC = ode_tests

.PHONY: all clean main tests run run_tests

all: main

main: $(MAIN_EXEC)

$(MAIN_EXEC): $(ALL_OBJS) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(ALL_OBJS) $(MAIN_OBJ) $(TEST_OBJS) $(MAIN_EXEC) $(TEST_EXEC)
	find . -name "*.o" -delete

run: $(MAIN_EXEC)
	./$(MAIN_EXEC)

# Compile check - just verify all files compile
compile_check: $(ALL_OBJS) $(MAIN_OBJ)
	@echo "All source files compiled successfully!"

.PHONY: help
help:
	@echo "Available targets:"
	@echo "  make          - Build main executable"
	@echo "  make main     - Build main executable"
	@echo "  make run      - Build and run main executable"
	@echo "  make compile_check - Verify all source files compile"
	@echo "  make clean    - Remove build artifacts"
