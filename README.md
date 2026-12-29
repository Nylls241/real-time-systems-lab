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

## Table of Contents

- [Real-Time Systems Lab](#real-time-systems-lab)
  - [Overview](#overview)
  - [Table of Contents](#table-of-contents)
  - [Deliverable 1: Task Modeling and Scenario Configuration](#deliverable-1-task-modeling-and-scenario-configuration)
  - [Deliverable 2: Scheduling Simulation](#deliverable-2-scheduling-simulation)
    - [Readiness assessment](#readiness-assessment)
    - [Policy and result behavior](#policy-and-result-behavior)
  - [Architecture and Repository Layout](#architecture-and-repository-layout)
  - [Getting Started](#getting-started)
    - [Prerequisites](#prerequisites)
      - [Installing Dependencies (Debian / Ubuntu)](#installing-dependencies-debian--ubuntu)
    - [Build and Run Tests](#build-and-run-tests)
    - [Run a Simulation and Generate a PDF Report](#run-a-simulation-and-generate-a-pdf-report)
  - [Scenario Configuration Format (`scenario.csv`)](#scenario-configuration-format-scenariocsv)
    - [Example Real-World-Inspired Scenarios](#example-real-world-inspired-scenarios)
  - [Project Roadmap](#project-roadmap)
  - [Documentation](#documentation)
  - [License](#license)

## Deliverable 1: Task Modeling and Scenario Configuration

Deliverable 1 provides the foundational task model and scenario-loading functionality:

| Feature | Status | Implementation |
| --- | --- | --- |
| Task model and timing validation ($0 < C \le D \le T$) | Implemented | `Task` |
| Task-set management and validation | Implemented | `TaskSet` |
| CSV scenario loading and validation | Implemented | `ScenarioLoader` |

## Deliverable 2: Scheduling Simulation

### Readiness assessment

**The scheduling and reporting core is implemented and tested, but Deliverable 2 is not fully complete against the feature table.** A `ResultRepository` has not been implemented, so results cannot yet be persisted for later retrieval and comparison (UC-08).

| ID | Feature | Status | Evidence / remaining work |
| --- | --- | --- | --- |
| FEAT-01 | Simulate with EDF | Implemented | Preemptive EDF selects the ready job with the earliest absolute deadline. Tests cover deadline ordering, preemption, and jobs with different release times. |
| FEAT-02 | Simulate with RM | Implemented | Preemptive RM assigns fixed priority by shortest period. A test verifies the fixed-priority behavior. |
| FEAT-03 | Generate simulation results | Partially implemented | `SimulationResult` records execution intervals and per-job timing/deadline data; the CLI/PDF report identifies deadline outcomes. Implement `ResultRepository` to save and reload results for later comparison. |

### Policy and result behavior

The Experimenter loads a validated task set from CSV, accepts `rm` or `edf`, and reports the schedule and job deadline outcomes. The simulator currently advances one time unit at a time over the task set's hyperperiod. A completed job meets its deadline if its completion time is no later than its absolute deadline. An unfinished job is counted as a miss only when its deadline falls within the simulated horizon.

The automated suite contains 25 tests, including EDF and RM cases. The default `make` target builds the Experimenter and generates a PDF with a time-scaled Gantt chart, utilization and response-time summaries, job outcomes, and modeling limitations. These are simulation results, not measurements of real Linux execution.

---

## Architecture and Repository Layout

The **Core Engine** is strictly decoupled from any GUI framework (such as the planned optional Qt interface) so that scheduling logic and timing measurements remain deterministic, lightweight, and testable from the command line.

```text
real-time-systems-lab/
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
│   ├── TaskSet.hpp                      # Task collection & workload validation interface
│   └── simulation/
│       ├── SchedulingSimulator.hpp      # EDF and RM scheduling interface
│       └── SimulationResult.hpp          # Schedule and job result types
├── src/
│   ├── loaders/
│   │   ├── scenario.csv                 # Sample real-time task set configuration
│   │   ├── scenarios/                   # Additional illustrative task sets
│   │   │   ├── robotic_arm.csv
│   │   │   ├── traffic_signal.csv
│   │   │   ├── smart_greenhouse.csv
│   │   │   └── deadline_policy_comparison.csv
│   │   └── ScenarioLoader.cpp           # CSV parsing, schema & error checking
│   ├── models/
│   │   ├── Task.cpp                     # Task timing constraint logic (0 < C <= D <= T)
│   │   └── TaskSet.cpp                  # Workload aggregation & validation logic
│   └── simulation/
│       ├── SchedulingSimulator.cpp      # EDF and RM simulation engine
│       └── SimulationResult.cpp         # Simulation result accessors
├── Experimenter.cpp                     # Scenario-to-simulation CLI
├── Makefile                             # Build, run, and PDF report targets
├── tools/
│   └── generate_simulation_pdf.py       # Gantt chart and PDF report generator
└── tests/
    ├── loaders/
    │   └── test_ScenarioLoader.cpp      # CSV schema, type & constraint error tests
    ├── models/
    │   ├── test_Task.cpp                # Task timing boundary unit tests
    │   └── test_TaskSet.cpp             # Non-empty & task-validity aggregation tests
    └── simulation/
        └── test_SchedulingSimulator.cpp  # EDF and RM behavior tests

```

---

## Getting Started

### Prerequisites

* **Operating System**: Linux (Ubuntu 22.04+ or Debian 12+ recommended)
* **Compiler**: `g++` ($\ge$ 11) or `clang++` ($\ge$ 14) with C++17 or C++20 support
* **Build System**: `cmake` ($\ge$ 3.16) and `make` or `ninja`
* **Testing Framework**: GoogleTest (`libgtest-dev`)
* **PDF Reports**: Python 3 and `pdflatex` with TikZ, `longtable`, and `booktabs`

#### Installing Dependencies (Debian / Ubuntu)

```bash
sudo apt update
sudo apt install -y build-essential cmake git libgtest-dev python3 \
  texlive-latex-extra texlive-pictures

```

### Build and Run Tests

1. **Clone the repository**
```bash
git clone https://github.com/Nylls241/real-time-systems-lab.git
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

### Run a Simulation and Generate a PDF Report

The default `make` builds the Experimenter and generates `build/simulation-report.pdf` using Rate Monotonic:

```bash
make
make run POLICY=edf
make report POLICY=edf
```

The PDF includes a time-scaled Gantt chart, processor utilization, response times, and per-job deadline outcomes. Long simulations are split into chart windows; change the window size with `REPORT_WINDOW=100`. Override the input with `SCENARIO=path/to/scenario.csv`.

`make run` prints results in the terminal but does not create a PDF. `make report` creates one PDF for the selected scenario at `build/simulation-report.pdf`; set `REPORT=...` to keep reports from different runs instead of overwriting that file. For example:

```bash
make report SCENARIO=src/loaders/scenarios/robotic_arm.csv \
  POLICY=edf REPORT=build/robotic-arm-report.pdf
make report SCENARIO=src/loaders/scenarios/smart_greenhouse.csv \
  POLICY=edf REPORT_WINDOW=10000 REPORT=build/smart-greenhouse-report.pdf
```

The simulator models an ideal single processor; simulated results are not a substitute for measurements on the target hardware and Linux configuration.

---

## Scenario Configuration Format (`scenario.csv`)

Task sets are defined via CSV files (see `src/loaders/scenario.csv`). Each row describes a periodic real-time task satisfying $0 < C \le D \le T$:

```csv
name,period,executionTime,deadline
sensor_imu,10,2,10
sensor_lidar,20,5,20
control_loop,50,10,50
```

* **`name`**: Symbolic task label (e.g., simulated periodic sensor acquisition or control task).
* **`period` ($T$)**: Activation period of the task ($T > 0$).
* **`executionTime` ($C$)**: Worst-Case Execution Time budget ($0 < C \le D$).
* **`deadline` ($D$)**: Relative deadline ($C \le D \le T$).

### Example Real-World-Inspired Scenarios

These examples model periodic workloads found in familiar systems. Task names describe the modeled activity; periods, execution budgets, and deadlines are **illustrative values for simulation**, not measurements from real devices or safety-certified timing requirements.

| Scenario | Real-system analogy | Example tasks |
| --- | --- | --- |
| [`robotic_arm.csv`](src/loaders/scenarios/robotic_arm.csv) | A small robotic arm or automated cell | Encoder sampling, motor control, trajectory updates, and vision inspection |
| [`traffic_signal.csv`](src/loaders/scenarios/traffic_signal.csv) | A periodic traffic-signal controller | Pedestrian-button polling, vehicle-sensor polling, phase updates, and health logging |
| [`smart_greenhouse.csv`](src/loaders/scenarios/smart_greenhouse.csv) | Greenhouse environmental monitoring and control | Moisture/temperature sampling, ventilation, irrigation, and logging |
| [`deadline_policy_comparison.csv`](src/loaders/scenarios/deadline_policy_comparison.csv) | A constructed controller/sensor workload for comparing schedulers | Tight-deadline sensor processing and a faster-period control task |

Run a scenario with either scheduling policy:

```bash
make run SCENARIO=src/loaders/scenarios/robotic_arm.csv POLICY=edf
make report SCENARIO=src/loaders/scenarios/traffic_signal.csv POLICY=rm
```

The deadline-policy example is intentionally chosen to show a difference between policies: under RM, the short-period control job runs before the urgent sensor job at time zero, causing the sensor job to miss its deadline; EDF runs the urgent job first. Generate separate reports to compare:

```bash
make report SCENARIO=src/loaders/scenarios/deadline_policy_comparison.csv \
  POLICY=rm REPORT=build/policy-rm.pdf
make report SCENARIO=src/loaders/scenarios/deadline_policy_comparison.csv \
  POLICY=edf REPORT=build/policy-edf.pdf
```

These simulations only model the listed periodic tasks on an ideal single processor. They do not model actual sensor hardware, physical processes, Linux scheduling latency, interrupts, or actuator response; use measured target-system data for real deployment decisions.

---

## Project Roadmap

| Version | Deliverable | Status | Key Features |
| --- | --- | --- | --- |
| **`v0.1.0`** | **Deliverable 1** | ✅ **Released** | `Task` ($0 < C \le D \le T$), `TaskSet`, CSV `ScenarioLoader`, GoogleTest suite |
| **`v0.2.0`** | **Deliverable 2** | 🚧 **Core implemented; repository pending** | EDF/RM simulation, per-job deadline outcomes, Gantt-chart PDF report; `ResultRepository` persistence remains |
| **`v0.3.0`** | **Deliverable 3** | ⏳ Planned | Native Linux real-time execution & `PerformanceMonitor` telemetry |
| **`v0.4.0`** | **Deliverable 4** | ⏳ Planned | System stress campaigns (`stress-ng`), `ftrace`/`perf` tracing, `PREEMPT_RT` comparison |
| **`v1.0.0`** | **Deliverable 5** | ⏳ Planned | Automated theoretical vs. empirical gap analysis & reproducible benchmark suite |
| **`v1.1.0`** | **Deliverable 6** | 💡 Optional | Decoupled Qt GUI for scenario configuration, execution control, and result plots |

---

## Documentation

* **[Functional & Technical Specification](docs/specification.md)** — System scope, timing models, and experimental objectives.
* **[System Component Architecture](docs/system_component_architecture.md)** — Class relationships and strict separation between Core Engine and UI.
* **[Use Cases](docs/use-case.md)** — Multi-sensor periodic acquisition and real-time scheduling scenarios.

---

## License

This project is licensed under the terms specified in the [LICENSE](LICENSE) file.