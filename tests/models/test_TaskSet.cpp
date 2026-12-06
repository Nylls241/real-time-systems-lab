#include <gtest/gtest.h>
#include "../../include/TaskSet.hpp"

// Fixture class: runs SetUp() fresh before every TEST_F below
class TaskSetTest : public ::testing::Test {
protected:
    TaskSet taskSet;
    Task validTask1{"Task1", 10, 2, 10};
    Task validTask2{"Task2", 20, 5, 15};
    Task invalidTask{"BadTask", 10, 12, 8}; // C > D -> invalid
};

// Test 1: Newly created TaskSet must be empty and invalid
TEST_F(TaskSetTest, StartsEmptyAndInvalid) {
    EXPECT_TRUE(taskSet.isEmpty());
    EXPECT_EQ(taskSet.getTaskCount(), 0u);
    EXPECT_FALSE(taskSet.isValid()); // Empty TaskSet is invalid by specification
}

// Test 2: Adding valid tasks updates count, emptiness, and retrieval order
TEST_F(TaskSetTest, AddValidTasksUpdatesStateAndOrder) {
    taskSet.addTask(validTask1);
    taskSet.addTask(validTask2);

    EXPECT_FALSE(taskSet.isEmpty());
    EXPECT_EQ(taskSet.getTaskCount(), 2u);
    EXPECT_TRUE(taskSet.isValid());

    const std::vector<Task>& stored = taskSet.getTasks();
    ASSERT_EQ(stored.size(), 2u); // ASSERT stops test immediately if size != 2 (avoids out-of-bounds crash)
    EXPECT_EQ(stored[0].getName(), "Task1");
    EXPECT_EQ(stored[1].getName(), "Task2");
}

// Test 3: If even one task in the set is invalid, TaskSet::isValid() must return false
TEST_F(TaskSetTest, IsValidReturnsFalseIfAnyTaskIsInvalid) {
    taskSet.addTask(validTask1);
    taskSet.addTask(invalidTask);
    taskSet.addTask(validTask2);

    EXPECT_EQ(taskSet.getTaskCount(), 3u);
    EXPECT_FALSE(taskSet.isValid());
}