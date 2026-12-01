#pragma once

#include "framework.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <vector>

class Day1: public Day<1> {
public:
    using LineType = uint64_t;
    using InputType = std::span<const LineType>;
    using RuntimeInputType = std::vector<LineType>;
    using OutputType = uint64_t;

    static RuntimeInputType getInput();

#if __has_embed("day1.txt") == __STDC_EMBED_FOUND__
    static consteval auto getConstInput() {
        // clang-format off
        static constexpr char bytes[] = {
            #embed "day1.txt"
        };
        // clang-format on

        constexpr size_t lineCount = std::ranges::count(bytes, '\n');
        std::array<LineType, lineCount> lines;

        const char *pos = std::begin(bytes);
        for (size_t i = 0; i < lineCount; i++) {
            uint64_t value = 0;
            auto [ptr, ec] = std::from_chars(pos, pos + std::size(bytes), value);
            if (ec != std::errc{}) {
                throw std::invalid_argument("Not a number");
            }
            lines[i] = value;
            pos = ptr + 1;
        }

        return lines;
    }
#endif

    template <typename comparisonOperator>
    static constexpr OutputType solve(InputType input) {
        std::vector copy(input.begin(), input.end());
        std::ranges::sort(copy);

        constexpr size_t defaultCount =
            comparisonOperator{}(std::numeric_limits<size_t>::min(), std::numeric_limits<size_t>::max())
                ? std::numeric_limits<size_t>::max()
                : std::numeric_limits<size_t>::min();

        struct Occurance {
            size_t count = defaultCount;
            uint64_t number = 0;
        };

        std::array<Occurance, 4> counts;
        auto comparer = [](const Occurance &a, const Occurance &b) -> bool {
            return comparisonOperator{}(a.count, b.count);
        };

        uint64_t comparing = std::numeric_limits<uint64_t>::max();
        size_t count = defaultCount;
        auto numberChanged = [&]() {
            counts[3] = {.count = count, .number = comparing}; // Known and acceptable off by one error
            std::sort(counts.begin(), counts.end(), comparer);
            count = 0;
        };

        for (size_t i = 0; i < copy.size(); i++) {
            if (comparing == copy[i]) {
                ++count;
                continue;
            }

            numberChanged();
            comparing = copy[i];
        }
        numberChanged();

        return counts[0].number * counts[1].number * counts[2].number;
    }

    static constexpr OutputType exercise1(InputType input) {
        return solve<std::greater<>>(input);
    }

    static constexpr OutputType exercise2(InputType input) {
        return solve<std::less<>>(input);
    }
};
