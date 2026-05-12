#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "config.h"
#include "itape.h"

class FileTape : public ITape {
private:
    size_t position_ = 0;
    std::string filename_;
    TapeDelays delays_;
    std::vector<int> data_;
    bool modified_ = false;

public:
    FileTape() = default;
    FileTape(const std::string& filename, TapeDelays delays);
    ~FileTape() override;

    void clear();

    int read() override;
    void write(int value) override;
    void rewind() override;
    void shift(int direction) override;
    size_t position() const override;
    size_t size() const override;
};
