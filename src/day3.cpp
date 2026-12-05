#include "day3.hpp"

#include <fstream>

using InputType = Day3::InputType<Day3::RuntimeContainer>;
using OutputType = Day3::OutputType;

InputType Day3::getInput() {
    std::ifstream in{getInputPath()};

    std::string line;
    std::getline(in, line);
    size_t dimensions = line.length();

    for (size_t i = 1; i < dimensions; i++) {
        std::string l;
        std::getline(in, l);
        line += l;
    }

    return Forest{dimensions, line};
}
