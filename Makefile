CXX       := g++
CXXFLAGS  := -Wall -O2 -MMD -MP
INC       := -Iinclude -I../a4-question-src/include -I../a4-question-src/test
LDFLAGS   := -lgtest -lgtest_main -pthread -lX11

SRC_DIR   := src
TEST_DIR  := ../a4-question-src/test
BUILD_DIR := build

# Source files in solution src/ directory
SRC_FILES := $(wildcard $(SRC_DIR)/*.cc)
OBJ_FILES := $(patsubst $(SRC_DIR)/%.cc,$(BUILD_DIR)/%.o,$(SRC_FILES))

# Test sources (GoogleTest & visual demos)
GTEST_FILES := $(TEST_DIR)/test_randomQ.cc
RTEST1      := $(TEST_DIR)/test_random1.cc
RTEST2      := $(TEST_DIR)/test_random2.cc

GTEST_OBJ := $(patsubst $(TEST_DIR)/%.cc,$(BUILD_DIR)/test_%.o,$(GTEST_FILES))
RTEST1_OBJ := $(patsubst $(TEST_DIR)/%.cc,$(BUILD_DIR)/test_%.o,$(RTEST1))
RTEST2_OBJ := $(patsubst $(TEST_DIR)/%.cc,$(BUILD_DIR)/test_%.o,$(RTEST2))

TEST_BIN   := $(BUILD_DIR)/tests
RTEST1_BIN := $(BUILD_DIR)/rtest1
RTEST2_BIN := $(BUILD_DIR)/rtest2

ALL_TESTS := $(TEST_BIN) $(RTEST1_BIN) $(RTEST2_BIN)

############################################################
# Default target
############################################################
all: test

############################################################
# Directory creation
############################################################
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

############################################################
# Compilation rules
############################################################
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cc | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(BUILD_DIR)/test_%.o: $(TEST_DIR)/%.cc | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

############################################################
# Linking
############################################################
$(TEST_BIN): $(GTEST_OBJ) $(OBJ_FILES)
	$(CXX) $^ -o $@ $(INC) -lgtest -lgtest_main -pthread

$(RTEST1_BIN): $(RTEST1_OBJ) $(OBJ_FILES)
	$(CXX) $^ -o $@ $(INC) -lX11

$(RTEST2_BIN): $(RTEST2_OBJ) $(OBJ_FILES)
	$(CXX) $^ -o $@ $(INC) -lX11

############################################################
# Aggregate test target
############################################################
test: $(ALL_TESTS)
	@echo "All test binaries built in $(BUILD_DIR). Run $(TEST_BIN) for unit tests."

############################################################
# Clean
############################################################
clean:
	rm -rf $(BUILD_DIR)

############################################################
# Dependencies
############################################################
-include $(wildcard $(BUILD_DIR)/*.d)

.PHONY: all clean test
