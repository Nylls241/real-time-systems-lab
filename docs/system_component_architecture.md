# System Component Architecture — Real-Time Scheduling and Performance Analysis under Linux

## 1. Architectural Overview

The **Real-Time Scheduling and Performance Analysis** system follows a **Layered Modular Architecture** divided into five logical subsystems:
```mermaid
flowchart TB
    subgraph UI["Presentation / CLI Layer"]
        CLI["Experimenter CLI / Controller"]
    end

    subgraph CORE["Domain Model Layer (Implemented)"]
        TASK["Task"]
        TASKSET["TaskSet"]
    end

    subgraph INPUT["Configuration & Loaders Layer"]
        LOADER["ScenarioLoader<br/>(Implemented)"]
        LOADCFG["LoadConfig"]
    end

    subgraph EXEC["Execution & Simulation Engines"]
        SIM["SchedulingSimulator<br/>(EDF / RM)"]
        LINUX["LinuxScenarioRunner"]
        METRICS["TimingCollector"]
    end

    subgraph ANALYSIS["Persistence & Analysis Layer"]
        REPO["ResultRepository"]
        COMP["ResultComparator &<br/>DeviationAnalyzer"]
    end

    subgraph EXT["External Environment & Tools"]
        FS[("File System<br/>(CSV / JSON)")]
        STRESS["stress-ng"]
        TRACE["ftrace / perf"]
        KERNEL["Linux Scheduler<br/>(Standard / PREEMPT_RT)"]
    end

    CLI --> LOADER
    CLI --> TASKSET
    CLI --> LOADCFG
    CLI --> SIM
    CLI --> LINUX
    CLI --> REPO
    CLI --> COMP

    LOADER --> TASKSET
    TASKSET -- "contient 1..*" --> TASK

    SIM --> TASKSET
    SIM --> REPO

    LINUX --> TASKSET
    LINUX --> LOADCFG
    LINUX --> METRICS
    LINUX --> KERNEL
    LINUX -. "spawns" .-> STRESS
    METRICS -. "reads" .-> TRACE
    METRICS --> REPO

    LOADER --> FS
    REPO --> FS
    COMP --> REPO
```

## 2. Component Descriptions

### 2.1 Domain Model Layer (`src/models/`) — *Implemented*

* **`Task` (`Task.hpp` / `Task.cpp`)**

  * **Role:** Core entity representing a single periodic real-time task defined by its name, period ($T$), worst-case execution time ($C$), and relative deadline ($D$).

  * **Responsibilities:** Stores immutable timing attributes and enforces the constrained-deadline validity invariant ($0 < C \le D \le T$).

  * **Traceability:** UC-01.

* **`TaskSet` (`TaskSet.hpp` / `TaskSet.cpp`)**

  * **Role:** Aggregate container managing a collection of `Task` instances as a unified workload.

  * **Responsibilities:** Supports adding tasks, querying collection size and emptiness, providing read-only iteration (`getTasks()`), and validating that the set is non-empty and all constituent tasks are valid.

  * **Traceability:** UC-01.

### 2.2 Configuration & Loaders Layer (`src/loaders/`) — *Partially Implemented*

* **`ScenarioLoader` (`ScenarioLoader.hpp` / `ScenarioLoader.cpp`)** — *Implemented*

  * **Role:** Input adapter responsible for ingesting external CSV scenario definitions into validated `TaskSet` objects.

  * **Responsibilities:** Opens CSV files, enforces the header schema (`name,period,executionTime,deadline`), parses numeric fields, validates each `Task` and the resulting `TaskSet`, and throws descriptive `std::runtime_error` exceptions on malformed or missing inputs.

  * **Traceability:** UC-01 (Preconditions & Variants A1/A2).

* **`LoadConfig` (Planned)**

  * **Role:** Configuration data structure encapsulating background system stress parameters (CPU workers, memory allocation, I/O operations, or zero-load baseline).

  * **Responsibilities:** Validates requested load intensities and verifies availability of external load tools prior to experiment execution.

  * **Traceability:** UC-03 (Variants A1, A2, E1, E2).

### 2.3 Execution & Simulation Engines (Planned)

* **`SchedulingSimulator` (Planned)**

  * **Role:** Deterministic discrete-event simulation engine computing theoretical task schedules.

  * **Responsibilities:** Accepts a validated `TaskSet` and a scheduling policy (**Earliest Deadline First \[EDF\]** or **Rate Monotonic \[RM\]**), simulates job releases and preemptions over a configured horizon, and outputs reference response times and theoretical deadline misses.

  * **Traceability:** UC-02, UC-04.

* **`LinuxScenarioRunner` (Planned)**

  * **Role:** Real-time execution orchestrator running periodic tasks as actual Linux threads or processes.

  * **Responsibilities:** Maps `Task` parameters to Linux scheduling policies (`SCHED_FIFO`, `SCHED_RR`, or `SCHED_DEADLINE`), optionally launches `stress-ng` according to `LoadConfig`, and coordinates run lifecycle and interruption handling.

  * **Traceability:** UC-05.

* **`TimingCollector` (Planned)**

  * **Role:** Instrumentation component capturing empirical runtime timestamps.

  * **Responsibilities:** Records job release, start, and completion timestamps via high-resolution clocks (`CLOCK_MONOTONIC`), optionally attaches `ftrace` or `perf` hooks, and flags incomplete datasets if instrumentation fails.

  * **Traceability:** UC-06.

### 2.4 Persistence & Analysis Layer (Planned)

* **`ResultRepository` (Planned)**

  * **Role:** Storage abstraction for persisting and retrieving experiment artifacts.

  * **Responsibilities:** Serializes simulation outputs, empirical Linux execution logs, and associated scenario/load metadata to disk (CSV/JSON), and reloads historical runs for consultation or comparison.

  * **Traceability:** UC-07.

* **`ResultComparator` & `DeviationAnalyzer` (Planned)**

  * **Role:** Analytical processing module evaluating timing behavior and discrepancies.

  * **Responsibilities:** Verifies scenario compatibility between simulation and Linux runs, computes response-time jitter and worst-case observed response times, identifies missed deadlines ($t_{\text{completion}} > D$), and highlights performance deltas between standard Linux and `PREEMPT_RT` kernels.

  * **Traceability:** UC-08, UC-09.

### 2.5 Presentation / CLI Layer (Planned)

* **`ExperimenterCLI` (Planned)**

  * **Role:** User-facing entry point (`main.cpp`) coordinating interactive or command-line workflows.

  * **Responsibilities:** Routes user commands to configuration loaders, simulation/execution engines, and analysis reports while formatting validation errors and results cleanly.

  * **Traceability:** All Use Cases (UC-01 through UC-09).

## 3. Architectural Boundaries and Testability Seams

Separating the system into these layers creates explicit **unit testing boundaries** for Google Test:

1. **Pure Domain & Analysis (`Task`, `TaskSet`, `SchedulingSimulator`, `ResultComparator`):** Zero OS or filesystem dependencies; tested directly via deterministic inputs and `EXPECT_EQ` / `EXPECT_NEAR` assertions.

2. **I/O & OS Adapters (`ScenarioLoader`, `ResultRepository`, `LinuxScenarioRunner`, `TimingCollector`):** Isolated behind clean interfaces so file parsing is tested with temporary files and OS-level tools (`stress-ng`, `ftrace`, `perf`) can be mocked or tested via dependency injection.