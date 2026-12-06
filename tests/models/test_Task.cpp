#include <gtest/gtest.h>
#include "../../include/Task.hpp"

// Test 1: Verify constructor stores values and getters return them accurately
TEST(TaskTest, ConstructorAndGettersWorkCorrectly) {
    // Arrange & Act
    Task task("ControlLoop", 20, 5, 15);

    // Assert
    EXPECT_EQ(task.getName(), "ControlLoop");
    EXPECT_EQ(task.getPeriod(), 20u);
    EXPECT_EQ(task.getExecutionTime(), 5u);
    EXPECT_EQ(task.getDeadline(), 15u);
}

// Test 2: Standard valid task where 0 < C < D < T
TEST(TaskTest, IsValidReturnsTrueForStandardConstrainedTask) {
    Task task("SensorRead", 10, 2, 8);
    EXPECT_TRUE(task.isValid());
}

// Test 3: Boundary case where executionTime == deadline == period (implicit deadline)
TEST(TaskTest, IsValidReturnsTrueWhenExecutionEqualsDeadlineAndPeriod) {
    Task task("MaxLoadTask", 10, 10, 10);
    EXPECT_TRUE(task.isValid());
}

// Test 4: Invalid when executionTime is 0 (violates 0 < C)
TEST(TaskTest, IsValidReturnsFalseWhenExecutionTimeIsZero) {
    Task task("ZeroExec", 10, 0, 5);
    EXPECT_FALSE(task.isValid());
}

// Test 5: Invalid when executionTime exceeds deadline (violates C <= D)
TEST(TaskTest, IsValidReturnsFalseWhenExecutionExceedsDeadline) {
    Task task("ImpossibleTask", 20, 12, 10);
    EXPECT_FALSE(task.isValid());
}

// Test 6: Invalid when deadline exceeds period (violates D <= T)
TEST(TaskTest, IsValidReturnsFalseWhenDeadlineExceedsPeriod) {
    Task task("ArbitraryDeadlineTask", 10, 4, 15);
    EXPECT_FALSE(task.isValid());
}

// Test 7: Invalid when all timing values are 0
TEST(TaskTest, IsValidReturnsFalseWhenAllTimingsAreZero) {
    Task task("EmptyTask", 0, 0, 0);
    EXPECT_FALSE(task.isValid());
}