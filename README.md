# Real-Time Systems Lab

Experimental C++ platform under Linux designed to model, simulate, and execute real-time task sets under temporal constraints, comparing theoretical scheduling behavior against real-world OS execution.

---

## Overview

In real-time systems, task correctness depends not only on logical output but also on meeting strict timing deadlines. While theoretical schedulability analysis and discrete-event simulation provide baseline guarantees, execution on a real Linux kernel introduces non-deterministic factors such as CPU contention, memory pressure, I/O latency, and OS preemption.

**Real-Time Systems Lab** provides an experimental environment to:

1. **Define and configure** periodic real-time task sets characterized by Period ($T$), Worst-Case Execution Time ($C$), and Relative Deadline ($D$).


2. **Simulate** deterministic scheduling policies (Earliest Deadline First, Rate Monotonic) as a theoretical reference.


3. **Execute** equivalent workloads natively under Linux (`SCHED_FIFO`, `SCHED_DEADLINE`) and measure empirical response times, jitter, and deadline misses.


4. **Benchmark** system behavior under synthetic load (`stress-ng`), kernel tracing (`ftrace`, `perf`), and standard vs. `PREEMPT_RT` kernels.



---

## Current Release: `v0.1.0` (Deliverable 1)

This release delivers the foundational **Task Modeling & Scenario Configuration** module of the Core Engine, consisting of **3 core functional features** (`src/`) and **1 quality-assurance unit test suite** (`tests/`):

### Functional Features (`src/`)

1. **Task Modeling & Timing Validation (`Task`)**: Defines a periodic real-time task characterized by its Period ($T$), Worst-Case Execution Time ($C$), and Relative Deadline ($D$), enforcing the constrained-deadline condition $0 < C \le D \le T$.
2. **Task Set Management (`TaskSet`)**: Aggregates individual tasks into a cohesive workload, computing aggregate processor utilization ($U = \sum C_i / T_i$) and validating that the task set is non-empty and all constituent tasks satisfy timing constraints.
3. **CSV Scenario Loading (`ScenarioLoader`)**: Imports and parses external `.csv` scenario configurations (`src/loaders/scenario.csv`) into validated `TaskSet` instances, with schema verification, data-type validation, and constraint error checking.

### Quality Assurance (`tests/`)

* **Unit Test Suite (GoogleTest)**: Automated test coverage across `test_Task.cpp`, `test_TaskSet.cpp`, and `test_ScenarioLoader.cpp`, verifying nominal task creation, boundary timing violations ($C > D$, $D > T$, zero/negative values), empty task sets, and malformed CSV inputs.

---

## Architecture & Repository Layout

The **Core Engine** is strictly decoupled from any GUI framework (such as the planned optional Qt interface) so that scheduling logic and timing measurements remain deterministic, lightweight, and testable from the command line.

```text
nylls241-real-time-systems-lab/
├── CMakeLists.txt                       # Root build configuration
├── LICENSE
├── README.md
├── docs/
│   ├── specification.md                 # Functional & technical requirements
│   ├── system_component_architecture.md # Software architecture & module interfaces
│   └── use-case.md                      # Experimental use cases & scenarios
├── include/
│   ├── ScenarioLoader.hpp               # CSV scenario parser interface
│   ├── Task.hpp                         # Real-time task entity & validation interface
│   └── TaskSet.hpp                      # Task collection & workload validation interface
├── src/
│   ├── loaders/
│   │   ├── scenario.csv                 # Sample real-time task set configuration
│   │   └── ScenarioLoader.cpp           # CSV parsing, schema & error checking
│   └── models/
│       ├── Task.cpp                     # Task timing constraint logic (0 < C <= D <= T)
│       └── TaskSet.cpp                  # Workload aggregation & validation logic
└── tests/
    ├── loaders/
    │   └── test_ScenarioLoader.cpp      # CSV schema, type & constraint error tests
    └── models/
        ├── test_Task.cpp                # Task timing boundary unit tests
        └── test_TaskSet.cpp             # Non-empty & task-validity aggregation tests

```

---

## Getting Started

### Prerequisites

* **Operating System**: Linux (Ubuntu 22.04+ or Debian 12+ recommended)
* **Compiler**: `g++` ($\ge$ 11) or `clang++` ($\ge$ 14) with C++17 or C++20 support
* **Build System**: `cmake` ($\ge$ 3.16) and `make` or `ninja`
* **Testing Framework**: GoogleTest (`libgtest-dev`)

#### Installing Dependencies (Debian / Ubuntu)

```bash
sudo apt update
sudo apt install -y build-essential cmake git libgtest-dev

```

### Build & Run Tests

1. **Clone the repository**
```bash
git clone https://github.com/nylls241/real-time-systems-lab.git
cd real-time-systems-lab

```


2. **Configure and compile**
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)

```


3. **Execute the unit test suite**
```bash
ctest --test-dir build --output-on-failure

```



---

## Scenario Configuration Format (`scenario.csv`)

Task sets are defined via CSV files (see `src/loaders/scenario.csv`). Each row describes a periodic real-time task satisfying $0 < C \le D \le T$:

```csv
id,name,period,wcet,deadline
1,sensor_imu,10,2,10
2,sensor_lidar,20,5,20
3,control_loop,50,10,50

```

* **`id`**: Unique task identifier.
* **`name`**: Symbolic task label (e.g., simulated periodic sensor acquisition or control task).
* **`period` ($T$)**: Activation period of the task ($T > 0$).
* **`wcet` ($C$)**: Worst-Case Execution Time budget ($0 < C \le D$).
* **`deadline` ($D$)**: Relative deadline ($C \le D \le T$).

---

## Project Roadmap

| Version | Deliverable | Status | Key Features |
| --- | --- | --- | --- |
| **`v0.1.0`** | **Deliverable 1** | ✅ **Released** | `Task` ($0 < C \le D \le T$), `TaskSet`, CSV `ScenarioLoader`, GoogleTest suite |
| **`v0.2.0`** | **Deliverable 2** | 🚧 **In Progress** | Discrete-event `SimulationEngine` & theoretical schedulers (`EDF`, `Rate Monotonic`) |
| **`v0.3.0`** | **Deliverable 3** | ⏳ Planned | Native Linux real-time execution & `PerformanceMonitor` telemetry |
| **`v0.4.0`** | **Deliverable 4** | ⏳ Planned | System stress campaigns (`stress-ng`), `ftrace`/`perf` tracing, `PREEMPT_RT` comparison |
| **`v1.0.0`** | **Deliverable 5** | ⏳ Planned | Automated theoretical vs. empirical gap analysis & reproducible benchmark suite |
| **`v1.1.0`** | **Deliverable 6** | 💡 Optional | Decoupled Qt GUI for scenario configuration, execution control, and result plots |

---

## Documentation

* **[Functional & Technical Specification](https://www.google.com/search?q=docs/specification.md)** — System scope, timing models, and experimental objectives.
* **[System Component Architecture](https://www.google.com/search?q=docs/system_component_architecture.md)** — Class relationships and strict separation between Core Engine and UI.
* **[Use Cases](https://www.google.com/search?q=docs/use-case.md)** — Multi-sensor periodic acquisition and real-time scheduling scenarios.

---

## License

This project is licensed under the terms specified in the [LICENSE](https://www.google.com/search?q=LICENSE) file.
 
