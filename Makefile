TARGET = tape
TEST_TARGET = tape_test
CXX = g++
SRCS_DIR = src/
OBJECTS_DIR = build/
GTEST_DIR = lib/googletest

CXXFLAGS = -g -O0 -std=c++17 -pthread -I$(SRCS_DIR) -Ilib/simpleini-4.25 -I$(GTEST_DIR)/include

SRCS = $(wildcard $(SRCS_DIR)*.cpp)
TEST_SRCS = $(wildcard $(SRCS_DIR)test_*.cpp)
BIN_SRCS = $(filter-out $(TEST_SRCS),$(SRCS))
BIN_OBJS = $(patsubst $(SRCS_DIR)%.cpp, $(OBJECTS_DIR)%.o, $(BIN_SRCS))
TEST_OBJS = $(patsubst $(SRCS_DIR)%.cpp, $(OBJECTS_DIR)%.o, $(filter-out $(SRCS_DIR)main.cpp,$(SRCS)))

GTEST_SRC = $(GTEST_DIR)/src/gtest-all.cc
GTEST_OBJ = $(OBJECTS_DIR)gtest-all.o
GTEST_MAIN_SRC = $(GTEST_DIR)/src/gtest_main.cc
GTEST_MAIN_OBJ = $(OBJECTS_DIR)gtest_main.o

.PHONY: all clean test

all: $(TARGET)

$(OBJECTS_DIR)%.o: $(SRCS_DIR)%.cpp | $(OBJECTS_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(GTEST_OBJ): $(GTEST_SRC) | $(OBJECTS_DIR)
	$(CXX) $(CXXFLAGS) -I$(GTEST_DIR) -c $< -o $@

$(GTEST_MAIN_OBJ): $(GTEST_MAIN_SRC) | $(OBJECTS_DIR)
	$(CXX) $(CXXFLAGS) -I$(GTEST_DIR) -c $< -o $@

$(OBJECTS_DIR):
	mkdir -p $@

$(TARGET): $(BIN_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $(TARGET)

$(TEST_TARGET): $(TEST_OBJS) $(GTEST_OBJ) $(GTEST_MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(OBJECTS_DIR)*.o $(TARGET) $(TEST_TARGET)
