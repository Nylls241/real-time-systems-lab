#include "simulation/SchedulingSimulator.hpp"
#include "simulation/SimulationResult.hpp"
#include "TaskSet.hpp"

#include <gtest/gtest.h>

TEST(SchedulingSimulatorEDF, SelectsTheReadyJobWithEarliestAbsoluteDeadline) {
    TaskSet tasks;
    tasks.addTask(Task("LongerDeadline", 4, 1, 4));
    tasks.addTask(Task("EarlierDeadline", 5, 1, 1));

    SchedulingSimulator simulator;
    const SimulationResult result = simulator.SimulateEDF(tasks);

    ASSERT_FALSE(result.GetExecutionTimeline().empty());
    const ExecutionSegment& first = result.GetExecutionTimeline().front();
    EXPECT_EQ(first.GetTaskName(), "EarlierDeadline");
    EXPECT_EQ(first.GetStartTime(), 0);
    EXPECT_EQ(first.GetEndTime(), 1);
    EXPECT_EQ(result.GetAlgorithm(), "Earliest Deadline First");
}

TEST(SchedulingSimulatorEDF, PreemptsWhenANewEarlierDeadlineJobIsReleased) {
    TaskSet tasks;
    tasks.addTask(Task("LongJob", 10, 4, 10));
    tasks.addTask(Task("ShortDeadline", 4, 1, 2));

    SchedulingSimulator simulator;
    const SimulationResult result = simulator.SimulateEDF(tasks);
    const auto& timeline = result.GetExecutionTimeline();

    ASSERT_GE(timeline.size(), 3u);
    EXPECT_EQ(timeline[0].GetTaskName(), "ShortDeadline");
    EXPECT_EQ(timeline[0].GetStartTime(), 0);
    EXPECT_EQ(timeline[0].GetEndTime(), 1);
    EXPECT_EQ(timeline[1].GetTaskName(), "LongJob");
    EXPECT_EQ(timeline[1].GetStartTime(), 1);
    EXPECT_EQ(timeline[1].GetEndTime(), 4);
    EXPECT_EQ(timeline[2].GetTaskName(), "ShortDeadline");
    EXPECT_EQ(timeline[2].GetStartTime(), 4);
    EXPECT_EQ(timeline[2].GetEndTime(), 5);
}

TEST(SchedulingSimulatorEDF, ComparesAbsoluteDeadlinesAcrossReleaseTimes) {
    TaskSet tasks;
    tasks.addTask(Task("EarlierAbsoluteDeadline", 20, 10, 10));
    tasks.addTask(Task("LaterAbsoluteDeadline", 6, 1, 6));

    SchedulingSimulator simulator;
    const SimulationResult result = simulator.SimulateEDF(tasks);
    const auto& timeline = result.GetExecutionTimeline();

    ASSERT_GE(timeline.size(), 3u);
    EXPECT_EQ(timeline[1].GetTaskName(), "EarlierAbsoluteDeadline");
    EXPECT_EQ(timeline[1].GetStartTime(), 1);
    EXPECT_EQ(timeline[1].GetEndTime(), 11);
}

TEST(SchedulingSimulatorRM, RetainsFixedPeriodPriority) {
    TaskSet tasks;
    tasks.addTask(Task("ShorterPeriod", 4, 1, 4));
    tasks.addTask(Task("EarlierDeadline", 5, 1, 1));

    SchedulingSimulator simulator;
    const SimulationResult result = simulator.SimulateRM(tasks);

    ASSERT_FALSE(result.GetExecutionTimeline().empty());
    EXPECT_EQ(result.GetExecutionTimeline().front().GetTaskName(), "ShorterPeriod");
    EXPECT_EQ(result.GetAlgorithm(), "Rate Monotonic");
}
