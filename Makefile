# Compiler and flags
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

# Folders and output name
SRC_DIR   := src
BUILD_DIR := build
TARGET    := cipherforge

# Platform settings: program name, folder creation, delete and run commands
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    ifdef MSYSTEM
        # MSYS2 / Git Bash: Unix-style shell
        MKDIR_CMD := mkdir -p $(BUILD_DIR)
        CLEAN_CMD := rm -rf $(BUILD_DIR) $(TARGET)
        RUN_CMD   := ./$(TARGET)
    else
        # Command Prompt / PowerShell
        MKDIR_CMD := if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
        CLEAN_CMD := if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR) & if exist $(TARGET) del /Q $(TARGET)
        RUN_CMD   := $(TARGET)
    endif
else
    MKDIR_CMD := mkdir -p $(BUILD_DIR)
    CLEAN_CMD := rm -rf $(BUILD_DIR) $(TARGET)
    RUN_CMD   := ./$(TARGET)
endif

# Every .cpp in src/ becomes an object file in build/
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Build the program (default target)
all: $(TARGET)

# Link all object files into the final program
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@

# Compile one .cpp into one .o (-MMD -MP also records which headers it uses)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Create the build folder when needed
$(BUILD_DIR):
	$(MKDIR_CMD)

# Rebuild automatically when a header changes
-include $(DEPS)

# Build, then run the program
run: all
	$(RUN_CMD)

# Remove compiled files
clean:
	$(CLEAN_CMD)

.PHONY: all run clean