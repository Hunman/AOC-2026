#include "day1.hpp"

#include <fstream>

using RuntimeInputType = Day1::RuntimeInputType;

RuntimeInputType Day1::getInput() {
    std::ifstream in{getInputPath()};

    size_t count = 0;
    for (std::string line; std::getline(in, line);) {
        count++;
    }
    in.clear();
    in.seekg(0);

    RuntimeInputType lines;
    lines.reserve(count);
    for (std::string line; std::getline(in, line);) {
        unsigned long long stoull = std::stoull(line);
        lines.emplace_back(stoull);
    }

    return lines;
}
