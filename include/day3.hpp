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

    static OutputType exercise1(const InputType &input);
    static OutputType exercise2(const InputType &input);
};
