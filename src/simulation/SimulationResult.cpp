#include "../../include/simulation/SimulationResult.hpp"

#include <utility>

/**
 * @brief Stores one job's timing data.
 *
 * The completion time is optional because a job can still be active when the
 * simulation horizon is reached.
 */
JobExecution::JobExecution(std::string taskName,
                           unsigned int releaseTime,
                           unsigned int startTime,
                           std::optional<unsigned int> completionTime,
                           unsigned int absoluteDeadline,
                           unsigned int executionTime)
    : taskName(std::move(taskName)),
      releaseTime(releaseTime),
      startTime(startTime),
      completionTime(completionTime),
      absoluteDeadline(absoluteDeadline),
      executionTime(executionTime) {}

const std::string& JobExecution::GetTaskName() const {
    return taskName;
}

unsigned int JobExecution::GetReleaseTime() const {
    return releaseTime;
}

unsigned int JobExecution::GetStartTime() const {
    return startTime;
}

std::optional<unsigned int> JobExecution::GetCompletionTime() const {
    return completionTime;
}

unsigned int JobExecution::GetAbsoluteDeadline() const {
    return absoluteDeadline;
}

unsigned int JobExecution::GetExecutionTime() const {
    return executionTime;
}

void JobExecution::SetStartTime(unsigned int startTime) {
    this->startTime = startTime;
}

void JobExecution::SetCompletionTime(unsigned int completionTime) {
    this->completionTime = completionTime;
}

/**
 * @brief Creates a processor-use interval for a task.
 *
 * Adjacent intervals for the same task can be merged by extending endTime.
 */
ExecutionSegment::ExecutionSegment(std::string taskName,
                                   unsigned int startTime,
                                   unsigned int endTime)
    : taskName(std::move(taskName)),
      startTime(startTime),
      endTime(endTime) {}

const std::string& ExecutionSegment::GetTaskName() const {
    return taskName;
}

unsigned int ExecutionSegment::GetStartTime() const {
    return startTime;
}

unsigned int ExecutionSegment::GetEndTime() const {
    return endTime;
}

void ExecutionSegment::SetEndTime(unsigned int endTime) {
    this->endTime = endTime;
}

const std::string& SimulationResult::GetAlgorithm() const {
    return algorithm;
}

// Return read-only references to avoid copying the recorded result collections.
const std::vector<ExecutionSegment>& SimulationResult::GetExecutionTimeline() const {
    return executionTimeline;
}

const std::vector<JobExecution>& SimulationResult::GetJobExecutions() const {
    return jobExecutions;
}

unsigned int SimulationResult::GetSimulationDuration() const {
    return simulationDuration;
}

void SimulationResult::SetAlgorithm(std::string algorithm) {
    this->algorithm = std::move(algorithm);
}

void SimulationResult::SetExecutionTimeline(
    const std::vector<ExecutionSegment>& executionTimeline) {
    this->executionTimeline = executionTimeline;
}

void SimulationResult::SetJobExecutions(
    const std::vector<JobExecution>& jobExecutions) {
    this->jobExecutions = jobExecutions;
}

void SimulationResult::SetSimulationDuration(unsigned int simulationDuration) {
    this->simulationDuration = simulationDuration;
}



