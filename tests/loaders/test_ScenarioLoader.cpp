#include <gtest/gtest.h>
#include <fstream>
#include <cstdio> // For std::remove
#include "../../include/ScenarioLoader.hpp"

class ScenarioLoaderTest : public ::testing::Test {
protected:
    ScenarioLoader loader;
    const std::string tempFile = "temp_test_scenario.csv";

    // Helper method to write any string content into our temporary CSV file
    void writeCsv(const std::string& content) {
        std::ofstream out(tempFile);
        out << content;
        out.close();
    }

    // Runs automatically after EACH test to clean up the temporary file
    void TearDown() override {
        std::remove(tempFile.c_str());
    }
};

// Test 1: Happy path - valid CSV with multiple tasks and blank lines
TEST_F(ScenarioLoaderTest, LoadsValidScenarioSuccessfully) {
    writeCsv(
        "name,period,executionTime,deadline\n"
        "NavTask,50,10,40\n"
        "\n" // Empty lines should be ignored gracefully
        "Telemetry,100,15,100\n"
    );

    TaskSet result = loader.loadScenario(tempFile);

    EXPECT_TRUE(result.isValid());
    ASSERT_EQ(result.getTaskCount(), 2u);

    const auto& tasks = result.getTasks();
    EXPECT_EQ(tasks[0].getName(), "NavTask");
    EXPECT_EQ(tasks[0].getPeriod(), 50u);
    EXPECT_EQ(tasks[0].getExecutionTime(), 10u);
    EXPECT_EQ(tasks[0].getDeadline(), 40u);

    EXPECT_EQ(tasks[1].getName(), "Telemetry");
    EXPECT_EQ(tasks[1].getPeriod(), 100u);
    EXPECT_EQ(tasks[1].getExecutionTime(), 15u);
    EXPECT_EQ(tasks[1].getDeadline(), 100u);
}

// Test 2: File does not exist
TEST_F(ScenarioLoaderTest, ThrowsWhenFileDoesNotExist) {
    EXPECT_THROW(loader.loadScenario("non_existent_file_12345.csv"), std::runtime_error);
}

// Test 3: File exists but is completely empty
TEST_F(ScenarioLoaderTest, ThrowsWhenFileIsEmpty) {
    writeCsv("");
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 4: Wrong CSV header column names
TEST_F(ScenarioLoaderTest, ThrowsOnInvalidHeader) {
    writeCsv(
        "task_name,T,C,D\n"
        "T1,10,2,10\n"
    );
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 5: Header only, zero task rows (results in empty invalid TaskSet)
TEST_F(ScenarioLoaderTest, ThrowsWhenFileContainsOnlyHeader) {
    writeCsv("name,period,executionTime,deadline\n");
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 6: Too few columns in a row
TEST_F(ScenarioLoaderTest, ThrowsOnMissingFields) {
    writeCsv(
        "name,period,executionTime,deadline\n"
        "T1,10,2\n"
    );
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 7: Too many columns in a row
TEST_F(ScenarioLoaderTest, ThrowsOnExtraFields) {
    writeCsv(
        "name,period,executionTime,deadline\n"
        "T1,10,2,10,99\n"
    );
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 8: Non-numeric string in an integer column
TEST_F(ScenarioLoaderTest, ThrowsOnNonNumericField) {
    writeCsv(
        "name,period,executionTime,deadline\n"
        "T1,abc,2,10\n"
    );
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 9: Partial number like "10ms" (tests position != value.size() check)
TEST_F(ScenarioLoaderTest, ThrowsOnTrailingCharactersInNumber) {
    writeCsv(
        "name,period,executionTime,deadline\n"
        "T1,10ms,2,10\n"
    );
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 10: Negative number in unsigned column
TEST_F(ScenarioLoaderTest, ThrowsOnNegativeNumber) {
    writeCsv(
        "name,period,executionTime,deadline\n"
        "T1,10,-2,10\n"
    );
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}

// Test 11: Valid CSV syntax, but task violates timing constraints (C > D)
TEST_F(ScenarioLoaderTest, ThrowsOnSemanticallyInvalidTask) {
    writeCsv(
        "name,period,executionTime,deadline\n"
        "T1,10,8,5\n"
    );
    EXPECT_THROW(loader.loadScenario(tempFile), std::runtime_error);
}