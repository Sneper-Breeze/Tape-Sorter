#pragma once

#include <memory>
#include <string>
#include "file_tape.h"
#include "config.h"

class ITape;

class TapeSorter
{
private:
    std::unique_ptr<ITape> input_;
    std::unique_ptr<ITape> output_;
    size_t mem_limit_bytes_;
    size_t chunk_size_;
    std::string tmp_tape_folder_;
    std::vector<FileTape> tmp_inp_tapes_{2};
    std::vector<FileTape> tmp_out_tapes_{2};

    void SortChunks();
    void MergeChunks();

public:
    TapeSorter(std::unique_ptr<ITape> input, std::unique_ptr<ITape> output, size_t mem_limit_bytes);

    void sort();
};
