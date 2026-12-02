#include "day2.hpp"

#include <fstream>

using InputType = Day2::InputType;
using OutputType = Day2::OutputType;

InputType Day2::getInput() {
    std::ifstream in{getInputPath()};

    InputType line;
    std::getline(in, line);

    return line;
}
