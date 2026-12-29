#include "../../include/simulation/SchedulingSimulator.hpp"
#include "../../include/simulation/SimulationResult.hpp"
#include "../../include/TaskSet.hpp"

#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

enum class SchedulingPolicy {
    EDF,
    RM
};

struct RuntimeJob {
    std::size_t taskIndex;
    std::size_t resultIndex;
    unsigned int remainingTime;
    bool hasStarted = false;
};

SimulationResult simulate(const TaskSet& tasks,
                          SchedulingPolicy policy,
                          const std::string& algorithmName) {
    SimulationResult result;
    result.SetAlgorithm(algorithmName);

    const auto& taskList = tasks.getTasks();
    if (taskList.empty()) {
        return result;
    }

    unsigned int hyperperiod = 1;
    for (const Task& task : taskList) {
        const unsigned int period = task.getPeriod();
        if (period == 0) {
            throw std::invalid_argument("Task periods must be greater than zero.");
        }

        const unsigned int divisor = std::gcd(hyperperiod, period);
        const unsigned int factor = period / divisor;
        if (hyperperiod > std::numeric_limits<unsigned int>::max() / factor) {
            throw std::overflow_error("Task-set hyperperiod exceeds the supported range.");
        }
        hyperperiod *= factor;
    }
    result.SetSimulationDuration(hyperperiod);

    std::vector<unsigned int> nextRelease(taskList.size(), 0);
    std::vector<RuntimeJob> runtimeJobs;
    std::vector<JobExecution> jobExecutions;
    std::vector<ExecutionSegment> executionTimeline;

    for (unsigned int time = 0; time < hyperperiod; ++time) {
        for (std::size_t taskIndex = 0; taskIndex < taskList.size(); ++taskIndex) {
            const Task& task = taskList[taskIndex];
            if (time != nextRelease[taskIndex]) {
                continue;
            }

            const size_t resultIndex = jobExecutions.size();
            jobExecutions.emplace_back(
                task.getName(),
                time,
                0,
                std::nullopt,
                time + task.getDeadline(),
                task.getExecutionTime());
            runtimeJobs.push_back(
                {taskIndex, resultIndex, task.getExecutionTime()});
            nextRelease[taskIndex] += task.getPeriod();
        }

        const auto hasHigherPriority = [&](std::size_t leftIndex, std::size_t rightIndex) {
            const RuntimeJob& left = runtimeJobs[leftIndex];
            const RuntimeJob& right = runtimeJobs[rightIndex];
            const Task& leftTask = taskList[left.taskIndex];
            const Task& rightTask = taskList[right.taskIndex];
            const JobExecution& leftJob = jobExecutions[left.resultIndex];
            const JobExecution& rightJob = jobExecutions[right.resultIndex];

            if (policy == SchedulingPolicy::RM &&
                leftTask.getPeriod() != rightTask.getPeriod()) {
                return leftTask.getPeriod() < rightTask.getPeriod();
            }
            if (leftJob.GetAbsoluteDeadline() != rightJob.GetAbsoluteDeadline()) {
                return leftJob.GetAbsoluteDeadline() < rightJob.GetAbsoluteDeadline();
            }
            if (leftJob.GetReleaseTime() != rightJob.GetReleaseTime()) {
                return leftJob.GetReleaseTime() < rightJob.GetReleaseTime();
            }
            return left.taskIndex < right.taskIndex;
        };

        std::size_t selectedJob = runtimeJobs.size();
        for (std::size_t jobIndex = 0; jobIndex < runtimeJobs.size(); ++jobIndex) {
            if (runtimeJobs[jobIndex].remainingTime == 0) {
                continue;
            }
            if (selectedJob == runtimeJobs.size() ||
                hasHigherPriority(jobIndex, selectedJob)) {
                selectedJob = jobIndex;
            }
        }

        if (selectedJob == runtimeJobs.size()) {
            continue;
        }

        RuntimeJob& runtimeJob = runtimeJobs[selectedJob];
        JobExecution& job = jobExecutions[runtimeJob.resultIndex];
        const std::string& taskName = job.GetTaskName();

        if (!runtimeJob.hasStarted) {
            job.SetStartTime(time);
            runtimeJob.hasStarted = true;
        }

        if (!executionTimeline.empty() &&
            executionTimeline.back().GetTaskName() == taskName &&
            executionTimeline.back().GetEndTime() == time) {
            executionTimeline.back().SetEndTime(time + 1);
        } else {
            executionTimeline.emplace_back(taskName, time, time + 1);
        }

        --runtimeJob.remainingTime;
        if (runtimeJob.remainingTime == 0) {
            job.SetCompletionTime(time + 1);
        }
    }

    result.SetJobExecutions(jobExecutions);
    result.SetExecutionTimeline(executionTimeline);
    return result;
}

}  // namespace

SimulationResult SchedulingSimulator::SimulateEDF(const TaskSet& tasks) {
    return simulate(tasks, SchedulingPolicy::EDF, "Earliest Deadline First");
}

SimulationResult SchedulingSimulator::SimulateRM(const TaskSet& tasks) {
    return simulate(tasks, SchedulingPolicy::RM, "Rate Monotonic");
}
