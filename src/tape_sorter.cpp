#include "tape_sorter.h"
#include "file_tape.h"
#include <algorithm>
#include <sys/stat.h>


TapeSorter::TapeSorter(std::unique_ptr<ITape> input, std::unique_ptr<ITape> output, size_t mem_limit_bytes)
: input_(std::move(input)), output_(std::move(output)), mem_limit_bytes_(mem_limit_bytes) {
    chunk_size_ = mem_limit_bytes_ / sizeof(int);
    tmp_tape_folder_ = load_tmp_tape_config("config.ini");

    mkdir(tmp_tape_folder_.c_str(), 0755);

    TapeDelays delays = load_config("config.ini");
    tmp_inp_tapes_[0] = FileTape(tmp_tape_folder_ + "/tape1.txt", delays);
    tmp_inp_tapes_[1] = FileTape(tmp_tape_folder_ + "/tape2.txt", delays);
    tmp_out_tapes_[0] = FileTape(tmp_tape_folder_ + "/tape3.txt", delays);
    tmp_out_tapes_[1] = FileTape(tmp_tape_folder_ + "/tape4.txt", delays);
}


void TapeSorter::SortChunks() {
    std::vector<int> tmp_data;
    bool switch_t = false;
    for(int i = 0; i < input_->size(); i++) {
        tmp_data.push_back(input_->read());
        input_->shift(1);
        if (tmp_data.size() >= chunk_size_) {
            std::sort(tmp_data.begin(), tmp_data.end());
            for (size_t k = 0; k < tmp_data.size(); k++) {
                tmp_inp_tapes_[0+switch_t].write(tmp_data[k]);
                tmp_inp_tapes_[0+switch_t].shift(1);
            }
            switch_t = !switch_t;
            tmp_data.clear();
        }
    }

    if (tmp_data.size() > 0) {
        std::sort(tmp_data.begin(), tmp_data.end());
        for (size_t k = 0; k < tmp_data.size(); k++) {
            tmp_inp_tapes_[0+switch_t].write(tmp_data[k]);
            tmp_inp_tapes_[0+switch_t].shift(1);
        }
        switch_t = !switch_t;
    }
}

void TapeSorter::MergeChunks() {
    while (tmp_inp_tapes_[1].size() != 0) {
        tmp_inp_tapes_[0].rewind();
        tmp_inp_tapes_[1].rewind();
        tmp_out_tapes_[0].clear();
        tmp_out_tapes_[1].clear();

        bool switch_t = false;
        while (tmp_inp_tapes_[0].position() < tmp_inp_tapes_[0].size() &&
               tmp_inp_tapes_[1].position() < tmp_inp_tapes_[1].size()) {
            int val1 = tmp_inp_tapes_[0].read();
            int val2 = tmp_inp_tapes_[1].read();

            size_t chunk_end0 = std::min(tmp_inp_tapes_[0].position() + chunk_size_,
                                          tmp_inp_tapes_[0].size());
            size_t chunk_end1 = std::min(tmp_inp_tapes_[1].position() + chunk_size_,
                                          tmp_inp_tapes_[1].size());

            for (size_t i = tmp_inp_tapes_[0].position(), j = tmp_inp_tapes_[1].position();
                 i < chunk_end0 && j < chunk_end1;) {
                if (val1 < val2) {
                    tmp_out_tapes_[0 + switch_t].write(val1);
                    tmp_out_tapes_[0 + switch_t].shift(1);

                    tmp_inp_tapes_[0].shift(1);
                    i++;
                    if (i < chunk_end0)
                        val1 = tmp_inp_tapes_[0].read();
                } else {
                    tmp_out_tapes_[0 + switch_t].write(val2);
                    tmp_out_tapes_[0 + switch_t].shift(1);
                    tmp_inp_tapes_[1].shift(1);
                    j++;
                    if (j < chunk_end1)
                        val2 = tmp_inp_tapes_[1].read();
                }
            }

            while (tmp_inp_tapes_[0].position() < chunk_end0) {
                tmp_out_tapes_[0 + switch_t].write(tmp_inp_tapes_[0].read());
                tmp_out_tapes_[0 + switch_t].shift(1);
                tmp_inp_tapes_[0].shift(1);
            }
            while (tmp_inp_tapes_[1].position() < chunk_end1) {
                tmp_out_tapes_[0 + switch_t].write(tmp_inp_tapes_[1].read());
                tmp_out_tapes_[0 + switch_t].shift(1);
                tmp_inp_tapes_[1].shift(1);
            }
            switch_t = !switch_t;
        }

        while (tmp_inp_tapes_[0].position() < tmp_inp_tapes_[0].size()) {
            tmp_out_tapes_[switch_t].write(tmp_inp_tapes_[0].read());
            tmp_out_tapes_[switch_t].shift(1);
            tmp_inp_tapes_[0].shift(1);
        }
        while (tmp_inp_tapes_[1].position() < tmp_inp_tapes_[1].size()) {
            tmp_out_tapes_[switch_t].write(tmp_inp_tapes_[1].read());
            tmp_out_tapes_[switch_t].shift(1);
            tmp_inp_tapes_[1].shift(1);
        }

        chunk_size_ *= 2;
        tmp_inp_tapes_.swap(tmp_out_tapes_);
    }
}

void TapeSorter::sort() {
    for (size_t t = 0; t < tmp_inp_tapes_.size(); t++) tmp_inp_tapes_[t].clear();
    for (size_t t = 0; t < tmp_out_tapes_.size(); t++) tmp_out_tapes_[t].clear();

    SortChunks();
    MergeChunks();

    tmp_inp_tapes_[0].rewind();
    for (size_t i = 0; i < tmp_inp_tapes_[0].size(); i++) {
        output_->write(tmp_inp_tapes_[0].read());
        output_->shift(1);
        tmp_inp_tapes_[0].shift(1);
    }
}
