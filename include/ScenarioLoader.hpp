#ifndef SCENARIO_LOADER_HPP
#define SCENARIO_LOADER_HPP

#include <string>

#include "TaskSet.hpp"
#include "Task.hpp"

/**
 * @class ScenarioLoader
 * @brief Loads predefined scenarios and creates TaskSet objects.
 *
 * A scenario describes a collection of periodic tasks
 * used for simulation experiments.
 */
class ScenarioLoader {

public:

    /**
     * @brief Loads a scenario from a file.
     *
     * @param filename Path to the scenario configuration file.
     * @return A TaskSet containing the loaded tasks.
     */
    TaskSet loadScenario(const std::string& filename) const ;
};

#endif // SCENARIO_LOADER_HPP
