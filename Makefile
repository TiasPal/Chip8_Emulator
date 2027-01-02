CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -Wshadow -Wpedantic -MMD -MP

LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET = chip8

BUILD_DIR = build

SOURCES = main.cpp chip8.cpp display.cpp

OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)

TEST_TARGET = $(BUILD_DIR)/cpu_test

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
	mkdir -p $(BUILD_DIR)

$(TEST_OBJECT): tests/cpu_test.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_TARGET): $(TEST_OBJECT) $(BUILD_DIR)/chip8.o
	$(CXX) $^ -o $@

run: $(TARGET)
	./$(TARGET) "$(ROM)" $(CPU_HZ)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

rebuild: clean
	$(MAKE) all

-include $(DEPS)
