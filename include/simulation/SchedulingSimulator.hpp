#ifndef SCHEDULING_SIMULATOR_HPP
#define SCHEDULING_SIMULATOR_HPP

class TaskSet;
class SimulationResult;

/**
 * @brief Simulates the scheduling of real-time task sets using different scheduling policies.
 *
 * The simulator supports RM (Rate Monotonic) and EDF (Earliest Deadline First).
 * It takes a TaskSet as input and produces a SimulationResult.
 */
class SchedulingSimulator {
public:

    /**
     * @brief Simulates a task set using the Earliest Deadline First (EDF) policy.
     *
     * @param tasks The set of real-time tasks to be simulated.
     * @return The result of the EDF scheduling simulation.
     */
    SimulationResult SimulateEDF(const TaskSet& tasks);

    /**
     * @brief Simulates a task set using the Rate Monotonic (RM) policy.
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