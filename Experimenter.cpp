#include "ScenarioLoader.hpp"
#include "simulation/SchedulingSimulator.hpp"
#include "simulation/SimulationResult.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <vector>

namespace {

void writeJsonString(const std::string& value) {
    static constexpr char hexDigits[] = "0123456789abcdef";
    std::cout << '"';
    for (const unsigned char character : value) {
        switch (character) {
        case '"':
            std::cout << "\\\"";
            break;
        case '\\':
            std::cout << "\\\\";
            break;
        case '\b':
            std::cout << "\\b";
            break;
        case '\f':
            std::cout << "\\f";
            break;
        case '\n':
            std::cout << "\\n";
            break;
        case '\r':
            std::cout << "\\r";
            break;
        case '\t':
            std::cout << "\\t";
            break;
        default:
            if (character < 0x20) {
                std::cout << "\\u00"
                          << hexDigits[character >> 4]
                          << hexDigits[character & 0x0f];
            } else {
                std::cout << character;
            }
        }
    }
    std::cout << '"';
}

void writeJsonResult(const std::string& scenarioPath,
                     const TaskSet& tasks,
                     const SimulationResult& result) {
    std::cout << "{\n  \"scenario\": ";
    writeJsonString(scenarioPath);
    std::cout << ",\n  \"algorithm\": ";
    writeJsonString(result.GetAlgorithm());
    std::cout << ",\n  \"duration\": " << result.GetSimulationDuration()
              << ",\n  \"tasks\": [";

    bool first = true;
    for (const Task& task : tasks.getTasks()) {
        std::cout << (first ? "\n" : ",\n") << "    {\"name\": ";
        writeJsonString(task.getName());
        std::cout << ", \"period\": " << task.getPeriod()
                  << ", \"execution_time\": " << task.getExecutionTime()
                  << ", \"deadline\": " << task.getDeadline() << '}';
        first = false;
    }

    std::cout << "\n  ],\n  \"execution_timeline\": [";
    first = true;
    for (const ExecutionSegment& segment : result.GetExecutionTimeline()) {
        std::cout << (first ? "\n" : ",\n") << "    {\"task\": ";
        writeJsonString(segment.GetTaskName());
        std::cout << ", \"start\": " << segment.GetStartTime()
                  << ", \"end\": " << segment.GetEndTime() << '}';
        first = false;
    }

    std::cout << "\n  ],\n  \"jobs\": [";
    first = true;
    for (const JobExecution& job : result.GetJobExecutions()) {
        std::cout << (first ? "\n" : ",\n") << "    {\"task\": ";
        writeJsonString(job.GetTaskName());
        std::cout << ", \"release\": " << job.GetReleaseTime()
                  << ", \"deadline\": " << job.GetAbsoluteDeadline()
                  << ", \"execution_time\": " << job.GetExecutionTime()
                  << ", \"completion\": ";
        if (job.GetCompletionTime().has_value()) {
            std::cout << *job.GetCompletionTime();
        } else {
            std::cout << "null";
        }
        std::cout << '}';
        first = false;
    }
    std::cout << "\n  ]\n}\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::vector<std::string> arguments;
    bool jsonOutput = false;
    for (int index = 1; index < argc; ++index) {
        if (std::string(argv[index]) == "--json") {
            jsonOutput = true;
        } else {
            arguments.emplace_back(argv[index]);
        }
    }

    if (arguments.size() > 2) {
        std::cerr << "Usage: " << argv[0]
                  << " [scenario.csv] [rm|edf] [--json]\n";
        return 2;
    }

    const std::string scenarioPath =
        arguments.empty() ? "src/loaders/scenario.csv" : arguments[0];
    const std::string policy = arguments.size() == 2 ? arguments[1] : "rm";
    if (policy != "rm" && policy != "edf") {
        std::cerr << "Invalid policy '" << policy << "'. Choose 'rm' or 'edf'.\n";
        return 2;
    }

    try {
        ScenarioLoader loader;
        const TaskSet tasks = loader.loadScenario(scenarioPath);

        SchedulingSimulator simulator;
        const SimulationResult result = policy == "edf"
            ? simulator.SimulateEDF(tasks)
            : simulator.SimulateRM(tasks);

        if (jsonOutput) {
            writeJsonResult(scenarioPath, tasks, result);
            return 0;
        }

        std::cout << "Loaded " << tasks.getTaskCount() << " tasks from "
                  << scenarioPath << '\n';
        std::cout << "\nAlgorithm: " << result.GetAlgorithm()
                  << "\nSimulation duration: "
                  << result.GetSimulationDuration() << "\n\n";

        std::cout << "Execution timeline:\n";
        for (const ExecutionSegment& segment : result.GetExecutionTimeline()) {
            std::cout << "  " << segment.GetTaskName() << ": ["
                      << segment.GetStartTime() << ", "
                      << segment.GetEndTime() << ")\n";
        }

        std::cout << "\nJob outcomes:\n";
        for (const JobExecution& job : result.GetJobExecutions()) {
            std::cout << "  " << job.GetTaskName()
                      << " release=" << job.GetReleaseTime()
                      << " deadline=" << job.GetAbsoluteDeadline();

            const auto completionTime = job.GetCompletionTime();
            if (completionTime.has_value()) {
                const bool deadlineMet =
                    *completionTime <= job.GetAbsoluteDeadline();
                std::cout << " completion=" << *completionTime
                          << (deadlineMet ? " deadline met" : " DEADLINE MISSED");
            } else if (job.GetAbsoluteDeadline() <= result.GetSimulationDuration()) {
                std::cout << " unfinished; DEADLINE MISSED";
            } else {
                std::cout << " unfinished at simulation horizon";
            }
            std::cout << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Experiment failed: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
