CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Isrc
SRC_DIR := src
BUILD_DIR := build
BIN := compressor

SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

.PHONY: all clean test

all: $(BIN)

$(BIN): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: all
	bash tests/test.sh

clean:
	rm -rf $(BUILD_DIR) $(BIN)
