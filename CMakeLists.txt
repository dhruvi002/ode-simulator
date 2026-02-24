cmake_minimum_required(VERSION 3.14)
project(ODESimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O3")

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/integrators/EulerIntegrator.cpp
    src/integrators/RungeKuttaIntegrator.cpp
    src/math/Matrix.cpp
    src/math/Vector.cpp
    src/math/MathOperators.cpp
    src/core/ODESystem.cpp
    src/core/Simulator.cpp
)

# Main executable
add_executable(ode_simulator src/main.cpp ${SOURCES})

# Google Test setup
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Test executable
add_executable(ode_tests
    tests/test_integrators.cpp
    tests/test_math.cpp
    tests/test_simulator.cpp
    tests/test_convergence.cpp
    ${SOURCES}
)

target_link_libraries(ode_tests gtest_main)

include(GoogleTest)
gtest_discover_tests(ode_tests)
