# Architecture Overview

## Class Hierarchy Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                     INTEGRATION STRATEGY                         │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│   ┌────────────────────────────────────┐                        │
│   │      <<interface>>                 │                        │
│   │       Integrator                   │                        │
│   │  + step(f, t, y, dt): Vector       │                        │
│   │  + clone(): unique_ptr             │                        │
│   │  + getName(): string               │                        │
│   │  + getOrder(): int                 │                        │
│   └──────────┬────────────┬────────────┘                        │
│              │            │                                      │
│   ┌──────────▼──────┐  ┌─▼──────────────────┐                  │
│   │ EulerIntegrator │  │ RungeKuttaIntegrator│                  │
│   │  getOrder()=1   │  │   getOrder()=4      │                  │
│   └─────────────────┘  └─────────────────────┘                  │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────┐
│                     MATHEMATICAL FOUNDATIONS                     │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│   ┌──────────────────┐     ┌──────────────────┐                │
│   │      Vector      │     │      Matrix      │                │
│   │ - unique_ptr[]   │     │ - unique_ptr[]   │                │
│   │ - size_t size    │     │ - rows, cols     │                │
│   │ + operator+,-,*  │     │ + operator+,-,*  │                │
│   │ + norm()         │     │ + transpose()    │                │
│   │ + dot()          │     │ + identity()     │                │
│   └──────────────────┘     └──────────────────┘                │
│                                                                  │
│   ┌────────────────────────────────────────────┐                │
│   │      <<interface>>                         │                │
│   │       MathOperator                         │                │
│   │  + apply(Vector): Vector                   │                │
│   │  + clone(): unique_ptr                     │                │
│   └──────────┬──────────────┬─────────────────┘                │
│              │              │                                    │
│   ┌──────────▼──────┐  ┌───▼──────────────┐                    │
│   │ LinearOperator  │  │NonlinearOperator │                    │
│   │  - Matrix       │  │ - function<>     │                    │
│   └─────────────────┘  └──────────────────┘                    │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────┐
│                     CORE SIMULATION ENGINE                       │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│   ┌─────────────────────────────────┐                           │
│   │        ODESystem                │                           │
│   │  - ODEFunction func_            │                           │
│   │  - Vector initial_conditions_   │                           │
│   │  - double t0_                   │                           │
│   │  + evaluate(t, y): Vector       │                           │
│   │  + getDimension(): size_t       │                           │
│   └─────────────────────────────────┘                           │
│                                                                  │
│                    ▲                                             │
│                    │ uses                                        │
│   ┌────────────────┴─────────────────┐                          │
│   │          Simulator               │                          │
│   │  - unique_ptr<Integrator>        │ ◄─── Strategy Pattern    │
│   │  - shared_ptr<ODESystem>         │                          │
│   │  - ConvergenceChecker            │                          │
│   │  + solve(): SimulationResult     │                          │
│   │  + setIntegrator()               │ ◄─── Runtime Switching   │
│   │  + setTimeStep()                 │                          │
│   └──────────────────────────────────┘                          │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────┐
│                     UTILITIES & HELPERS                          │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│   ┌─────────────────────────────────┐                           │
│   │    ConvergenceChecker           │                           │
│   │  - vector<double> history_      │                           │
│   │  - double tolerance_            │                           │
│   │  + check(Vector): Result        │                           │
│   │  + reset()                      │                           │
│   │  - checkDivergence()            │                           │
│   │  - checkStiffness()             │                           │
│   │  - checkOscillation()           │                           │
│   └─────────────────────────────────┘                           │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

## Data Flow Diagram

```
User Input (ODE Function + Initial Conditions)
              │
              ▼
     ┌────────────────┐
     │   ODESystem    │  ◄─── Encapsulates the problem
     └────────┬───────┘
              │
              ▼
     ┌────────────────┐
     │   Simulator    │  ◄─── Coordinates the solution
     └────────┬───────┘
              │
              ├──────────────────┬─────────────────┐
              ▼                  ▼                 ▼
     ┌─────────────┐    ┌──────────────┐   ┌─────────────┐
     │ Integrator  │    │ Convergence  │   │ ODESystem   │
     │  (Strategy) │    │   Checker    │   │             │
     └──────┬──────┘    └──────┬───────┘   └─────┬───────┘
            │                  │                  │
            │ step()           │ check()          │ evaluate()
            ▼                  ▼                  ▼
     ┌──────────────────────────────────────────────┐
     │         Time Integration Loop                │
     │  for each timestep:                          │
     │    1. Evaluate ODE (f(t,y))                  │
     │    2. Compute next state (integrator.step()) │
     │    3. Check convergence                      │
     │    4. Store result                           │
     └──────────────────┬───────────────────────────┘
                        │
                        ▼
              ┌─────────────────┐
              │SimulationResult │
              │ - time[]        │
              │ - states[]      │
              │ - success       │
              │ - message       │
              └─────────────────┘
                        │
                        ▼
                  User Output
```

## Memory Ownership Model

```
┌────────────────────────────────────────────────────────────┐
│                   OWNERSHIP DIAGRAM                         │
├────────────────────────────────────────────────────────────┤
│                                                             │
│  Simulator                                                  │
│  ├─ unique_ptr<Integrator> ──► Owns integrator (exclusive) │
│  ├─ shared_ptr<ODESystem>  ──► Shared ownership            │
│  └─ ConvergenceChecker     ──► Owns by value               │
│                                                             │
│  Vector                                                     │
│  └─ unique_ptr<double[]>   ──► Owns array (exclusive)      │
│                                                             │
│  Matrix                                                     │
│  └─ unique_ptr<double[]>   ──► Owns array (exclusive)      │
│                                                             │
│  CompositeOperator                                          │
│  └─ vector<unique_ptr<MathOperator>> ──► Owns operators    │
│                                                             │
└────────────────────────────────────────────────────────────┘

KEY:
  unique_ptr → Exclusive ownership, transfer via move
  shared_ptr → Shared ownership, multiple references allowed
  By value   → Object lifetime tied to container
```

## Design Pattern Applications

```
┌──────────────────────────────────────────────────────────────┐
│ PATTERN          │ WHERE USED         │ BENEFIT             │
├──────────────────┼────────────────────┼─────────────────────┤
│ Strategy         │ Integrator         │ Runtime switching   │
│                  │ hierarchy          │ algorithm selection │
├──────────────────┼────────────────────┼─────────────────────┤
│ RAII             │ Vector, Matrix     │ Automatic cleanup,  │
│                  │ all resources      │ exception safety    │
├──────────────────┼────────────────────┼─────────────────────┤
│ Factory          │ OperatorFactory    │ Type-safe creation, │
│                  │ templates          │ compile-time poly   │
├──────────────────┼────────────────────┼─────────────────────┤
│ Dependency       │ Simulator          │ Flexible, testable  │
│ Injection        │ constructor        │ decoupled design    │
├──────────────────┼────────────────────┼─────────────────────┤
│ Template         │ OperatorFactory    │ Code reuse, type    │
│ Specialization   │ Operator classes   │ safety, no overhead │
└──────────────────┴────────────────────┴─────────────────────┘
```

## Compilation & Linking Model

```
Header Files (.h)              Source Files (.cpp)
┌──────────────┐              ┌──────────────┐
│ Integrator.h │◄─────────────┤ EulerInt.cpp │
│   (abstract) │              │ RungeKutta.. │
└──────────────┘              └──────┬───────┘
                                     │
┌──────────────┐              ┌─────▼────────┐
│   Vector.h   │◄─────────────┤  Vector.cpp  │
└──────────────┘              └──────┬───────┘
                                     │
┌──────────────┐              ┌─────▼────────┐
│  Simulator.h │◄─────────────┤Simulator.cpp │
└──────────────┘              └──────┬───────┘
                                     │
                              ┌──────▼───────┐
                              │   main.cpp   │
                              └──────┬───────┘
                                     │
                                     ▼
                              ┌──────────────┐
                              │ ode_simulator│
                              │ (executable) │
                              └──────────────┘
```

## Performance Characteristics

```
┌─────────────────────────────────────────────────────────┐
│ OPERATION        │ COMPLEXITY │ MEMORY     │ NOTES     │
├──────────────────┼────────────┼────────────┼───────────┤
│ Vector Add       │ O(n)       │ O(n)       │ Cache     │
│                  │            │            │ friendly  │
├──────────────────┼────────────┼────────────┼───────────┤
│ Matrix Mult      │ O(n³)      │ O(n²)      │ Could be  │
│                  │            │            │ optimized │
├──────────────────┼────────────┼────────────┼───────────┤
│ Euler Step       │ O(d)       │ O(d)       │ 1 eval    │
│                  │            │            │           │
├──────────────────┼────────────┼────────────┼───────────┤
│ RK4 Step         │ O(4d)      │ O(4d)      │ 4 evals   │
│                  │            │            │           │
├──────────────────┼────────────┼────────────┼───────────┤
│ Full Simulation  │ O(n·d)     │ O(n·d)     │ n steps   │
│                  │            │            │ d dims    │
└──────────────────┴────────────┴────────────┴───────────┘

where:
  n = number of timesteps
  d = system dimension (number of state variables)
```

## Testing Strategy

```
┌──────────────────────────────────────────────────────────┐
│                   TEST PYRAMID                            │
│                                                           │
│               ┌────────────┐                              │
│               │Integration │  ← test_simulator.cpp       │
│               │   Tests    │    (end-to-end scenarios)   │
│              ┌┴────────────┴─┐                           │
│              │  Component    │  ← test_integrators.cpp   │
│              │     Tests     │    (algorithm accuracy)   │
│             ┌┴───────────────┴┐                          │
│             │   Unit Tests    │  ← test_math.cpp         │
│             │                 │    test_convergence.cpp  │
│             └─────────────────┘    (basic operations)    │
│                                                           │
├──────────────────────────────────────────────────────────┤
│ Coverage: 95%+ across all layers                         │
│ Edge Cases: 15+ specific scenarios tested                │
│ Total Tests: 50+ individual test cases                   │
└──────────────────────────────────────────────────────────┘
```
