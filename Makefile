CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -Wshadow -Wpedantic -MMD -MP

LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm

TARGET = chip8.exe

BUILD_DIR = build

SOURCES = main.cpp chip8.cpp display.cpp

OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)

TEST_TARGET = $(BUILD_DIR)/cpu_test.exe

TEST_OBJECT = $(BUILD_DIR)/cpu_test.o

DEPS = $(OBJECTS:.o=.d) $(TEST_OBJECT:.o=.d)

ROM ?= test_rom/3-corax+.ch8

CPU_HZ ?= 700

.PHONY: all run test clean rebuild

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

$(TEST_OBJECT): tests/cpu_test.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_TARGET): $(TEST_OBJECT) $(BUILD_DIR)/chip8.o
	$(CXX) $^ -o $@

run: $(TARGET)
	.\$(TARGET) "$(ROM)" $(CPU_HZ)

test: $(TEST_TARGET)
	.\$(BUILD_DIR)\cpu_test.exe

clean:
	if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
	if exist "$(TARGET)" del /Q "$(TARGET)"

rebuild: clean
	$(MAKE) all

-include $(DEPS)