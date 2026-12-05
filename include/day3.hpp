#pragma once

#include "framework.hpp"

#include <cstdint>
#include <vector>

class Day3: public Day<3> {
public:
    using RuntimeContainer = std::vector<bool>;

    template <size_t S>
    using CompileTimeContainer = std::array<bool, S>;

    template <typename Container = RuntimeContainer>
    class Forest {
    public:
        constexpr Forest(size_t dimensions, std::string_view input):
            dimensions(dimensions) {
            if constexpr (std::is_same_v<Container, RuntimeContainer>) {
                _trees = Container(dimensions * dimensions, false);
            }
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
        Container _trees;

        friend Day3;
    };

    template <typename C>
    using InputType = Forest<C>;

    using OutputType = uint64_t;

    static InputType<RuntimeContainer> getInput();

#if __has_embed("day3.txt") == __STDC_EMBED_FOUND__
    static consteval auto getConstInput() {
        // clang-format off
        static constexpr char bytes[] = {
            #embed "day3.txt"
        };
        // clang-format on

        constexpr std::string_view input{std::begin(bytes), std::end(bytes)};

        constexpr size_t dimensions = input.find_first_of('\n');
        return Forest<CompileTimeContainer<dimensions * dimensions>>{dimensions, input};
    }
#endif

    template <typename C>
    static constexpr bool isSquare(
        const InputType<C> &input,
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

    template <typename C>
    static constexpr OutputType exercise1(const InputType<C> &input) {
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

    template <typename C>
    static constexpr OutputType exercise2(const InputType<C> &input) {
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
