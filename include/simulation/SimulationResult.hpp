#ifndef SIMULATION_RESULT_HPP
#define SIMULATION_RESULT_HPP

#include <optional>
#include <string>
#include <vector>

// Information about a task activation.
class JobExecution {
    private: 
        int taskId;
        unsigned int releaseTime; 
        unsigned int startTime; 
        std::optional<unsigned int> completionTime; 
        unsigned int absoluteDeadline; 
        unsigned int executionTime; 
};

// An interval during which a Job uses the processor.
class ExecutionSegment{
    private: 
        int taskId; 
        unsigned startTime; 
        unsigned int endTime; 
};

// Set the results of the simulation.
class SimulationResult { 
    private:
        std::string algorithm; 
        std::vector<ExecutionSegment> executionTimeline;
        std::vector<JobExecution> jobExecutions; 
        unsigned int simulationDuration; 

    public : 
        // Constructors 

        // Getters

        // Setters 
        void SetAlgorithm(std::string NameAlgoUse);

        // Methods (Actions)

};

#endif