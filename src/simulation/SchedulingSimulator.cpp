#include "../../include/simulation/SchedulingSimulator.hpp"
#include "../../include/simulation/SimulationResult.hpp"
#include "../../include/TaskSet.hpp"

#include <algorithm>

bool compareTasks(const Task& a, const Task& b) {
    return a.getPeriod() < b.getPeriod();
}

/**
 * @brief Simulates a task set using the Rate Monotonic (RM) policy.
 *
 * RM assigns fixed priorities based on task periods:
 * tasks with shorter periods receive higher priorities.
 *
 * @param tasks The set of real-time tasks to be simulated.
 * @return The result of the RM scheduling simulation.
 */
SimulationResult SchedulingSimulator::SimulateRM(const TaskSet& tasks) {
    SimulationResult result; 
    result.SetAlgorithm("Rate Monotonic");

    // Copy, since tasks is const and sorting changes the order.
    auto orderedTasks = tasks.getTasks();

    // Sort tasks by ascending period (index 0 = highest fixed priority)
    std::sort(orderedTasks.begin(), orderedTasks.end(), compareTasks);  

    // 

    return result; 

}