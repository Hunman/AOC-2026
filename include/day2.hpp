#pragma once

#include "framework.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

class Day2: public Day<2> {
public:
    using InputType = std::string;
    using RuntimeInputType = std::string_view;
    using OutputType = uint64_t;

    static InputType getInput();

#if __has_embed("day2.txt") == __STDC_EMBED_FOUND__
    static consteval std::string_view getConstInput() {
        // clang-format off
        static constexpr char bytes[] = {
            #embed "day2.txt"
        };
        // clang-format on

        return std::string_view(std::begin(bytes), std::end(bytes) - 1);
    }
#endif

    static constexpr uint8_t getIndex(const char c) {
        switch (c) {
            case 'r':
                return 0;
            case 'o':
                return 1;
            case 'y':
                return 2;
            case 'g':
                return 3;
            case 'b':
                return 4;
            case 'v':
                return 5;
            default:
                std::unreachable();
        }
    }

    static constexpr OutputType exercise1(const RuntimeInputType input) {
        size_t sum = 0;

        char start = 'r'; // Always starting on red
        for (const char dest: input) {
            sum += static_cast<size_t>((getIndex(dest) - getIndex(start) + 5) % 6 + 1);
            start = dest;
        }

        return sum;
    }

    static constexpr OutputType exercise2(const RuntimeInputType input) {
        std::array<size_t, 6> counts = {0};

        for (const auto c: input) {
            counts[getIndex(c)]++;
        }

        InputType newInput;
        newInput.reserve(input.size());

        for (const auto c: {'r', 'v', 'b', 'g', 'y', 'o'}) {
            newInput.append(counts.at(getIndex(c)), c);
        }

        return exercise1(newInput);
    }
};
