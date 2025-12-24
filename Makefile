CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -fopenmp -I include
LDFLAGS = -fopenmp

SRC_DIR = src
INC_DIR = include
BIN_DIR = bin

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
TARGET = $(BIN_DIR)/main

all: $(TARGET)

$(TARGET): $(SOURCES) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BIN_DIR)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
