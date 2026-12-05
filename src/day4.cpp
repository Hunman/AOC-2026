#include "day4.hpp"

#include <fstream>

Day4::RuntimeInputType Day4::getInput() {
    std::ifstream in{getInputPath()};

    RuntimeInputType lines;
    for (std::string line; std::getline(in, line);) {
        lines.emplace_back(line);
    }

    return lines;
}
