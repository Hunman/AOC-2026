#pragma once

#include "framework.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>
#include <span>

class Day4: public Day<4> {
public:
    using InnerType = std::string_view;
    using InputType = std::span<const InnerType>;
    using RuntimeInputType = std::vector<std::string>;
    using OutputType = uint64_t;

    static RuntimeInputType getInput();

#if __has_embed("day4.txt") == __STDC_EMBED_FOUND__
    static consteval auto getConstInput() {
        // clang-format off
        static constexpr char bytes[] = {
            #embed "day4.txt"
        };
        // clang-format on

        constexpr size_t lineCount = std::ranges::count(bytes, '\n');
        std::array<InnerType, lineCount> lines;

        const char *pos = std::begin(bytes);
        for (size_t i = 0; i < lineCount; i++) {
            auto eol = std::string_view{pos, std::end(bytes)}.find_first_of('\n');
            lines[i] = std::string_view{pos, eol};
            pos += eol + 1; // +1 so the next line won't start at the `\n`
        }

        return lines;
    }
#endif

    static constexpr char wildcard = '?';

    static constexpr OutputType solveOne(const InnerType &input) {
        std::string attempt{input};
        for (size_t attemptLength = 1; attemptLength < input.length(); attemptLength++) {
            auto ret = [&]() -> std::optional<size_t> {
                std::copy_n(input.begin(), attemptLength, attempt.begin());
                for (size_t i = attemptLength; i < input.length(); i++) {
                    char &c = attempt[i % attemptLength];
                    const char inspected = input[i];
                    if (c == wildcard) {
                        c = inspected;
                        continue;
                    }
                    if (c != inspected && inspected != wildcard) {
                        return std::nullopt;
                    }
                }

                return attemptLength;
            }();
            if (ret) {
                return ret.value();
            }
        }

        return input.length();
    }

    template <typename T>
    static constexpr OutputType exercise1(const T &input) {
        return std::ranges::fold_left(input | std::views::transform(solveOne), 0uz, std::plus{});
    }

    template <typename T>
    static constexpr OutputType exercise2(const T &input) {
        const std::string all = std::ranges::fold_left(input, std::string{}, std::plus{});

        return solveOne(all);
    }
};
