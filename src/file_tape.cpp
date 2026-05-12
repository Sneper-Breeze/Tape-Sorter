#include "file_tape.h"
#include <chrono>
#include <thread>
#include <iostream>


FileTape::FileTape(const std::string& filename, TapeDelays delays) : filename_(filename), delays_(delays) {
    std::ifstream file(filename_);
    if (!file) return;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty())
            data_.push_back(std::stoi(line));
    }
}

FileTape::~FileTape() {
    if (modified_) {
        std::ofstream file(filename_);
        if (!file) {
            std::cerr << "Failed to save tape file: " << filename_ << "\n";
            return;
        }

        for (int value : data_) {
            file << value << "\n";
        }
    }
}

int FileTape::read() {
    std::this_thread::sleep_for(delays_.read_delay);
    return data_.at(position_);
}

void FileTape::write(int value) {
    std::this_thread::sleep_for(delays_.write_delay);
    if (position_ == data_.size()) {
        data_.push_back(value);
    } else {
        data_.at(position_) = value;
    }
    modified_ = true;
}

void FileTape::rewind() {
    std::this_thread::sleep_for(delays_.rewind_delay);
    position_ = 0;
}

void FileTape::clear() {
    data_.clear();
    position_ = 0;
    modified_ = true;
}

void FileTape::shift(int direction) {
    std::this_thread::sleep_for(delays_.shift_delay);

    if (direction > 0 && position_ < size()) {
        ++position_;
    } else if (direction < 0 && position_ > 0) {
        --position_;
    }
}

size_t FileTape::position() const {
    return position_;
}

size_t FileTape::size() const {
    return data_.size();
}
