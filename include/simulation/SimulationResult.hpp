#ifndef SIMULATION_RESULT_HPP
#define SIMULATION_RESULT_HPP

#include <optional>
#include <string>
#include <vector>

/**
 * @brief Records the timing information for one released task job.
 *
 * Times are measured from the beginning of the simulation. A missing
 * completion time means the job did not finish during the simulated horizon.
 */
class JobExecution {
private:
    std::string taskName;
    unsigned int releaseTime;
    unsigned int startTime;
    std::optional<unsigned int> completionTime;
    unsigned int absoluteDeadline;
    unsigned int executionTime;

public:
    /**
     * @brief Creates a record for one task job.
     * @param taskName Name identifying the task that released the job.
     * @param releaseTime Time at which the job became ready.
     * @param startTime Time at which the job first received processor time.
     * @param completionTime Completion time, or empty if the job is unfinished.
     * @param absoluteDeadline Deadline time for this job, measured from simulation start.
     * @param executionTime Processor time required by the job.
     */
    JobExecution(std::string taskName,
                 unsigned int releaseTime,
                 unsigned int startTime,
                 std::optional<unsigned int> completionTime,
                 unsigned int absoluteDeadline,
                 unsigned int executionTime);

    /// @return The name of the task that released this job.
    const std::string& GetTaskName() const;
    /// @return The job's release time.
    unsigned int GetReleaseTime() const;
    /// @return The time the job first received processor time.
    unsigned int GetStartTime() const;
    /// @return The completion time, or an empty optional if unfinished.
    std::optional<unsigned int> GetCompletionTime() const;
    /// @return The job's absolute deadline.
    unsigned int GetAbsoluteDeadline() const;
    /// @return The processor time required by the job.
    unsigned int GetExecutionTime() const;

    /// @brief Records the first time this job received processor time.
    void SetStartTime(unsigned int startTime);
    /// @brief Records when this job finished execution.
    void SetCompletionTime(unsigned int completionTime);
};

/**
 * @brief An interval during which a task executes on the processor.
 *
 * The represented interval is half-open: [startTime, endTime).
 */
class ExecutionSegment {
private:
    std::string taskName;
    unsigned int startTime;
    unsigned int endTime;

public:
    /**
     * @brief Creates an execution interval for a task.
     * @param taskName Name identifying the executing task.
     * @param startTime Inclusive start of the interval.
     * @param endTime Exclusive end of the interval.
     */
    ExecutionSegment(std::string taskName,
                     unsigned int startTime,
                     unsigned int endTime);

    /// @return The name of the executing task.
    const std::string& GetTaskName() const;
    /// @return The inclusive start time.
    unsigned int GetStartTime() const;
    /// @return The exclusive end time.
    unsigned int GetEndTime() const;

    /// @brief Extends or shortens the interval by updating its exclusive end.
    void SetEndTime(unsigned int endTime);
};

/**
 * @brief Collects the schedule and job outcomes produced by a simulation.
 *
 * The timeline contains processor execution intervals; job records contain
 * release, execution, completion, and deadline times.
 */
class SimulationResult {
private:
    std::string algorithm;
    std::vector<ExecutionSegment> executionTimeline;
    std::vector<JobExecution> jobExecutions;
    unsigned int simulationDuration = 0;

public:
    /// @return The name of the scheduling algorithm used.
    const std::string& GetAlgorithm() const;
    /// @return The execution intervals in chronological order.
    const std::vector<ExecutionSegment>& GetExecutionTimeline() const;
    /// @return The recorded jobs, including jobs unfinished at the horizon.
    const std::vector<JobExecution>& GetJobExecutions() const;
    /// @return The simulated duration. Defaults to zero for an empty result.
    unsigned int GetSimulationDuration() const;

    /// @brief Sets the name of the scheduling algorithm used.
    void SetAlgorithm(std::string algorithm);
    /// @brief Replaces the execution timeline with the supplied intervals.
    void SetExecutionTimeline(const std::vector<ExecutionSegment>& executionTimeline);
    /// @brief Replaces the recorded job executions.
    void SetJobExecutions(const std::vector<JobExecution>& jobExecutions);
    /// @brief Sets the simulated duration.
    void SetSimulationDuration(unsigned int simulationDuration);
};

#endif