#pragma once

#include <chrono>
#include <string>

struct TapeDelays {
    std::chrono::milliseconds read_delay{0};
    std::chrono::milliseconds write_delay{0};
    std::chrono::milliseconds rewind_delay{0};
    std::chrono::milliseconds shift_delay{0};
};

TapeDelays load_config(const std::string& path);

std::string load_tmp_tape_config(const std::string& path);
