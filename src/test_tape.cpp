#include <gtest/gtest.h>
#include "file_tape.h"
#include "tape_sorter.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <memory>

static std::string tmp_file(const char* name) {
    return std::string("/tmp/test_tape_") + name;
}

static void make_file(const std::string& path, const std::vector<int>& data) {
    std::ofstream f(path);
    for (int v : data) f << v << "\n";
}

class FileTapeTest : public ::testing::Test {
protected:
    TapeDelays zero_delays;
    std::string path;

    void SetUp() override {
        path = tmp_file("test.txt");
    }

    void TearDown() override {
        std::remove(path.c_str());
        for (int i = 1; i <= 4; i++)
            std::remove(tmp_file(("tape" + std::to_string(i) + ".txt").c_str()).c_str());
    }
};

TEST_F(FileTapeTest, WriteAndRead) {
    make_file(path, {0, 0, 0});
    FileTape tape(path, zero_delays);
    tape.write(42);
    EXPECT_EQ(tape.read(), 42);
}

TEST_F(FileTapeTest, WriteThenShiftThenRead) {
    make_file(path, {0, 0});
    FileTape tape(path, zero_delays);
    tape.write(10);
    tape.shift(1);
    tape.write(20);
    tape.rewind();
    EXPECT_EQ(tape.read(), 10);
    tape.shift(1);
    EXPECT_EQ(tape.read(), 20);
}

TEST_F(FileTapeTest, RewindResetsPosition) {
    make_file(path, {1, 2, 3});
    FileTape tape(path, zero_delays);
    tape.shift(1);
    tape.shift(1);
    EXPECT_EQ(tape.position(), 2);
    tape.rewind();
    EXPECT_EQ(tape.position(), 0);
    EXPECT_EQ(tape.read(), 1);
}

TEST_F(FileTapeTest, ShiftBackward) {
    make_file(path, {5, 10, 15});
    FileTape tape(path, zero_delays);
    tape.shift(1);
    tape.shift(1);
    EXPECT_EQ(tape.read(), 15);
    tape.shift(-1);
    EXPECT_EQ(tape.read(), 10);
    tape.shift(-1);
    EXPECT_EQ(tape.read(), 5);
}

TEST_F(FileTapeTest, StaysAtBoundsOnShift) {
    make_file(path, {1});
    FileTape tape(path, zero_delays);
    tape.shift(-1);
    EXPECT_EQ(tape.position(), 0);
    tape.shift(1);
    EXPECT_EQ(tape.position(), 1);
    tape.shift(1);
    EXPECT_EQ(tape.position(), 1);
}

TEST_F(FileTapeTest, ClearRemovesAllData) {
    make_file(path, {1, 2, 3});
    FileTape tape(path, zero_delays);
    tape.clear();
    EXPECT_EQ(tape.size(), 0);
    EXPECT_EQ(tape.position(), 0);
}

TEST_F(FileTapeTest, AppendBeyondEnd) {
    make_file(path, {1, 2});
    FileTape tape(path, zero_delays);
    tape.shift(1);
    tape.shift(1);
    EXPECT_EQ(tape.position(), tape.size());
    tape.write(3);
    EXPECT_EQ(tape.size(), 3);
    tape.rewind();
    EXPECT_EQ(tape.read(), 1);
    tape.shift(1);
    EXPECT_EQ(tape.read(), 2);
    tape.shift(1);
    EXPECT_EQ(tape.read(), 3);
}

TEST_F(FileTapeTest, MissingFileCreatesEmptyTape) {
    std::remove(path.c_str());
    FileTape tape(path, zero_delays);
    EXPECT_EQ(tape.size(), 0);
    tape.write(7);
    tape.rewind();
    EXPECT_EQ(tape.read(), 7);
}

TEST_F(FileTapeTest, EmptyFileHasZeroSize)
{
    std::ofstream(path).close();
    FileTape tape(path, zero_delays);
    EXPECT_EQ(tape.size(), 0);
}

TEST_F(FileTapeTest, CalculatesSize) {
    make_file(path, {10, 20, 30, 40});
    FileTape tape(path, zero_delays);
    EXPECT_EQ(tape.size(), 4);
}

TEST_F(FileTapeTest, OverwriteSamePosition) {
    make_file(path, {0});
    FileTape tape(path, zero_delays);
    tape.write(100);
    tape.rewind();
    EXPECT_EQ(tape.read(), 100);
    tape.write(200);
    tape.rewind();
    EXPECT_EQ(tape.read(), 200);
}

class TapeSorterTest : public ::testing::Test {
protected:
    TapeDelays zero_delays;

    void run_sort(const std::vector<int>& input, std::vector<int>& output) {
        std::string inp = tmp_file("sort_in.txt");
        std::string out = tmp_file("sort_out.txt");
        make_file(inp, input);

        {
            auto in_tape = std::make_unique<FileTape>(inp, zero_delays);
            auto out_tape = std::make_unique<FileTape>(out, zero_delays);
            TapeSorter sorter(std::move(in_tape), std::move(out_tape), 40);
            sorter.sort();
        }

        output.clear();
        std::ifstream f(out);
        std::string line;
        while (std::getline(f, line))
            if (!line.empty())
                output.push_back(std::stoi(line));

        std::remove(inp.c_str());
        std::remove(out.c_str());
    }
};

TEST_F(TapeSorterTest, AlreadySorted) {
    std::vector<int> result;
    run_sort({1, 2, 3, 4, 5}, result);
    EXPECT_EQ(result, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST_F(TapeSorterTest, ReverseOrder) {
    std::vector<int> result;
    run_sort({5, 4, 3, 2, 1}, result);
    EXPECT_EQ(result, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST_F(TapeSorterTest, SingleElement) {
    std::vector<int> result;
    run_sort({42}, result);
    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], 42);
}

TEST_F(TapeSorterTest, EmptyInput) {
    std::vector<int> result;
    run_sort({}, result);
    EXPECT_TRUE(result.empty());
}

TEST_F(TapeSorterTest, Duplicates) {
    std::vector<int> result;
    run_sort({3, 1, 3, 1, 3}, result);
    EXPECT_EQ(result, std::vector<int>({1, 1, 3, 3, 3}));
}

TEST_F(TapeSorterTest, MultipleChunks) {
    std::vector<int> input;
    for (int i = 99; i >= 0; i--) input.push_back(i);
    std::vector<int> result;
    run_sort(input, result);
    ASSERT_EQ(result.size(), 100);
    for (size_t i = 0; i < result.size(); i++)
        EXPECT_EQ(result[i], (int)i);
}
