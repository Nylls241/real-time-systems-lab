#include "../../include/ScenarioLoader.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>

/**
 * @brief Loads a task set from a CSV scenario file.
 *
 * The CSV file must contain the following columns:
 * name,period,executionTime,deadline
 *
 * @param filename Path to the scenario file.
 * @return A TaskSet containing the loaded tasks.
 *
 * @throws std::runtime_error If the file cannot be opened,
 *         if its format is invalid, or if a task is invalid.
 */
TaskSet ScenarioLoader::loadScenario(const std::string& filename) const
{
    // 1. Open the scenario file.
    std::ifstream file(filename);

    if (!file.is_open())
    {
        throw std::runtime_error("Unable to open scenario file: " + filename);
    }

    TaskSet taskSet;
    std::string line;
    unsigned int lineNumber = 0;

    // 2. Read and verify the CSV header.
    if (!std::getline(file, line))
    {
        throw std::runtime_error("Scenario file is empty.");
    }

    ++lineNumber;

    if (line != "name,period,executionTime,deadline")
    {
        throw std::runtime_error("Invalid CSV header.");
    }

    // 3. Read each task from the CSV file.
    while (std::getline(file, line))
    {
        ++lineNumber;

        // Ignore empty lines.
        if (line.empty())
        {
            continue;
        }

        std::istringstream stream(line);

        std::string name;
        std::string periodStr;
        std::string executionTimeStr;
        std::string deadlineStr;
        std::string extra;

        // 4. Extract the CSV fields.
        if (!std::getline(stream, name, ',') ||
            !std::getline(stream, periodStr, ',') ||
            !std::getline(stream, executionTimeStr, ',') ||
            !std::getline(stream, deadlineStr, ',') ||
            std::getline(stream, extra, ','))
        {
            throw std::runtime_error(
                "Invalid number of fields at line " +
                std::to_string(lineNumber));
        }

        // 5. Convert string values into unsigned integers.
        auto parseUnsigned = [&](const std::string& value,
                                 const std::string& fieldName) -> unsigned int
        {
            try
            {
                std::size_t position = 0;
                unsigned long number = std::stoul(value, &position);

                if (position != value.size() ||
                    number > std::numeric_limits<unsigned int>::max())
                {
                    throw std::runtime_error("Invalid value");
                }

                return static_cast<unsigned int>(number);
            }
            catch (const std::exception&)
            {
                throw std::runtime_error(
                    "Invalid " + fieldName +
                    " at line " + std::to_string(lineNumber));
            }
        };

        unsigned int period =
            parseUnsigned(periodStr, "period");

        unsigned int executionTime =
            parseUnsigned(executionTimeStr, "executionTime");

        unsigned int deadline =
            parseUnsigned(deadlineStr, "deadline");

        // 6. Create and validate the task.
        Task task(name, period, executionTime, deadline);

        if (!task.isValid())
        {
            throw std::runtime_error(
                "Invalid task parameters at line " +
                std::to_string(lineNumber));
        }

        // 7. Add the task to the task set.
        taskSet.addTask(task);
    }

    // 8. Validate the final task set.
    if (!taskSet.isValid())
    {
        throw std::runtime_error("The loaded task set is invalid.");
    }

    return taskSet;
}