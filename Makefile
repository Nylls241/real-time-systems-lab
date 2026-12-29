CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
CPPFLAGS := -Iinclude
PYTHON ?= python3

BUILD_DIR := build
PROGRAM := $(BUILD_DIR)/experimenter
REPORT := $(BUILD_DIR)/simulation-report.pdf
REPORT_GENERATOR := tools/generate_simulation_pdf.py
REPORT_WINDOW ?= 200
SCENARIO ?= src/loaders/scenario.csv
POLICY ?= rm

SOURCES := \
	Experimenter.cpp \
	src/models/Task.cpp \
	src/models/TaskSet.cpp \
	src/loaders/ScenarioLoader.cpp \
	src/simulation/SchedulingSimulator.cpp \
	src/simulation/SimulationResult.cpp

HEADERS := \
	include/ScenarioLoader.hpp \
	include/Task.hpp \
	include/TaskSet.hpp \
	include/simulation/SchedulingSimulator.hpp \
	include/simulation/SimulationResult.hpp

.PHONY: all run report

all: report

$(PROGRAM): $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(PROGRAM)
	./$(PROGRAM) "$(SCENARIO)" "$(POLICY)"

report: $(PROGRAM) $(REPORT_GENERATOR)
	$(PYTHON) $(REPORT_GENERATOR) \
		--experimenter $(PROGRAM) \
		--scenario "$(SCENARIO)" \
		--policy "$(POLICY)" \
		--output "$(REPORT)" \
		--window "$(REPORT_WINDOW)"
