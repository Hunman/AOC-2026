#include "day3.hpp"

#include <fstream>

using InputType = Day3::InputType;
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

bool Day3::isSquare(const InputType &input, size_t col, size_t row, size_t sideLength, [[maybe_unused]] size_t offset) {
    const bool top = input[col + offset, row];
    const bool right = input[col + sideLength, row + offset];
    const bool bottom = input[col + sideLength - offset, row + sideLength];
    const bool left = input[col, row + sideLength - offset];

    return top && right && bottom && left;
}

OutputType Day3::exercise1(const InputType &input) {
    size_t ret = 0;

    for (size_t y = 0; y < input.dimensions - 1; y++) {
        for (size_t x = 0; x < input.dimensions - 1; x++) {
            if (!input[x, y]) {
                continue;
            }

            auto maxSideLength = std::min(input.dimensions - x, input.dimensions - y);
            for (size_t sideLength = 1; sideLength < maxSideLength; sideLength++) {
                if (isSquare(input, x, y, sideLength)) {
                    ret++;
                }
            }
        }
    }

    return ret;
}

OutputType Day3::exercise2([[maybe_unused]] const InputType &input) {
    size_t ret = 0;

    for (size_t y = 0; y < input.dimensions - 1; y++) {
        for (size_t x = 0; x < input.dimensions - 1; x++) {
            if (!input[x, y]) {
                continue;
            }

            for (size_t offset = 0; offset <= x; offset++) {
                auto maxSideLength = std::min(input.dimensions - (x - offset), input.dimensions - y);
                for (size_t sideLength = 1; sideLength < maxSideLength; sideLength++) {
                    if (sideLength <= offset) { // Out of bounds
                        continue;
                    }
                    if (isSquare(input, x - offset, y, sideLength, offset)) {
                        ret++;
                    }
                }
            }
        }
    }

    return ret;
}
