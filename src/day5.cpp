#include "day5.hpp"

#include <fstream>

using InputType = Day5::RuntimeInputType;

InputType Day5::getInput() {
    std::ifstream in{getInputPath()};

    RuntimeInputType buttons;
    std::string input{};
    while (in >> input) {
        buttons.push_back(parseButton(input));
    }

    return buttons;
}
