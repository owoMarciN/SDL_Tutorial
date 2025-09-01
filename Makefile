# Makefile for SDL3 Project (Linux / MSYS2 bash compatible)

# Specify the SDL3 installation directory 
SDL3_PATH := /d/msys64/ucrt64

# Compiler settings
CXX := g++
CXXFLAGS := -std=c++17 -Wall -g
INCLUDES := -I$(SDL3_PATH)/include -I./include

# Linker settings
LDFLAGS := -L$(SDL3_PATH)/lib -lSDL3 -lSDL3_ttf -lSDL3_image -lSDL3_sound
# -lSDL3_mixer

# Project structure
SRC_DIR := src
BIN_DIR := bin
BUILD_DIR := build
TARGET := $(BIN_DIR)/Game.exe

# Source files
SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# Default rule
all: $(BUILD_DIR) $(BIN_DIR) $(TARGET)
	@echo Build complete.

# Link the executable
$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $^ $(LDFLAGS)
	@cp "$(SDL3_PATH)/bin/SDL3.dll" "$(BIN_DIR)/"
	@cp "$(SDL3_PATH)/bin/SDL3_ttf.dll" "$(BIN_DIR)/"
	@cp "$(SDL3_PATH)/bin/SDL3_image.dll" "$(BIN_DIR)/"
#	@cp "$(SDL3_PATH)/bin/SDL3_mixer.dll" "$(BIN_DIR)/"
	@cp "$(SDL3_PATH)/bin/SDL3_sound.dll" "$(BIN_DIR)/"

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Create directories
$(BIN_DIR) $(BUILD_DIR):
	mkdir -p "$@"

# Clean up
clean:
	rm -rf "$(BUILD_DIR)"
	rm -f "$(BIN_DIR)/Game.exe"
	rm -f "$(BIN_DIR)/SDL3.dll"
	rm -f "$(BIN_DIR)/SDL3_ttf.dll"
	rm -f "$(BIN_DIR)/SDL3_image.dll"
#	rm -f "$(BIN_DIR)/SDL3_mixer.dll"
	rm -f "$(BIN_DIR)/SDL3_sound.dll"

.PHONY: all clean
