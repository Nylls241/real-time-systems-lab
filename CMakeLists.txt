cmake_minimum_required(VERSION 3.14)
project(RealTimeSchedulerTests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically download and build Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Compile your application's core classes into a reusable library
add_library(scheduler_core
    src/models/Task.cpp
    src/models/TaskSet.cpp
    src/loaders/ScenarioLoader.cpp
    src/simulation/SchedulingSimulator.cpp
    src/simulation/SimulationResult.cpp
)

target_include_directories(scheduler_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Enable CMake's test runner (CTest)
enable_testing()

# Build the test executable containing all 3 test files
add_executable(unit_tests
    tests/models/test_Task.cpp
    tests/models/test_TaskSet.cpp
    tests/loaders/test_ScenarioLoader.cpp
    tests/simulation/test_SchedulingSimulator.cpp
)

# Link your core library + GTest (gtest_main provides the main() function)
target_link_libraries(unit_tests
    PRIVATE
    scheduler_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(unit_tests)