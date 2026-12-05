#pragma once

#include "framework.hpp"

#include <cstdint>
#include <vector>

class Day3: public Day<3> {
public:
    class Forest {
    public:
        constexpr Forest(size_t dimensions, std::string_view input):
            dimensions(dimensions),
            _trees(dimensions * dimensions, false) {
            size_t treePos = 0;
            for (size_t i = 0; i < input.length(); i++) {
                if (input[i] == '\n') {
                    continue;
                }
                _trees[treePos++] = input[i] == '#';
            }
        }

        constexpr bool operator[](size_t col, size_t row) const {
            return _trees[row * dimensions + col];
        }

        const size_t dimensions;

    private:
        std::vector<bool> _trees;

        friend Day3;
    };

    using InputType = Forest;
    using OutputType = uint64_t;

    static InputType getInput();

    static bool isSquare(const InputType &input, size_t col, size_t row, size_t sideLength, size_t offset = 0);


    static constexpr bool isSquare(
        const InputType &input,
        const size_t col,
        const size_t row,
        const size_t sideLength,
        const size_t offset = 0
    ) {
        const bool top = input[col + offset, row];
        const bool right = input[col + sideLength, row + offset];
        const bool bottom = input[col + sideLength - offset, row + sideLength];
        const bool left = input[col, row + sideLength - offset];

        return top && right && bottom && left;
    }

    static constexpr OutputType exercise1(const InputType &input) {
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

    static constexpr OutputType exercise2(const InputType &input) {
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
};
