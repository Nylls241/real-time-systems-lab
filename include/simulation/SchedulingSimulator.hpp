#ifndef SCHEDULING_SIMULATOR_HPP
#define SCHEDULING_SIMULATOR_HPP

class TaskSet;
class SimulationResult;

/**
 * @brief Simulates the scheduling of real-time task sets using different scheduling policies.
 *
 * The simulator takes a validated TaskSet as input and simulates one
 * hyperperiod, returning job records and a processor execution timeline.
 */
class SchedulingSimulator {
public:

    /**
     * @brief Simulates a task set using preemptive Earliest Deadline First.
     *
     * At each time unit, the ready job with the earliest absolute deadline runs.
     *
     * @param tasks The set of real-time tasks to be simulated.
     * @return The result of the EDF scheduling simulation.
     */
    SimulationResult SimulateEDF(const TaskSet& tasks);

    /**
     * @brief Simulates a task set using preemptive Rate Monotonic.
     *
     * RM assigns fixed priorities based on task periods:
     * tasks with shorter periods receive higher priorities.
     *
     * @param tasks The set of real-time tasks to be simulated.
     * @return The result of the RM scheduling simulation.
     */
    SimulationResult SimulateRM(const TaskSet& tasks);
};

#endif