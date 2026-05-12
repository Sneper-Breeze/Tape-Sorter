#include <iostream>
#include <memory>
#include <string>
#include "config.h"
#include "file_tape.h"
#include "tape_sorter.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>\n";
        return 1;
    }

    std::string input_path = argv[1];
    std::string output_path = argv[2];

    TapeDelays delays = load_config("config.ini");

    auto input = std::make_unique<FileTape>(input_path, delays);
    auto output = std::make_unique<FileTape>(output_path, delays);

    TapeSorter sorter(std::move(input), std::move(output), 40);

    sorter.sort();

    std::cout << "Sorting complete.\n";
    return 0;
}
