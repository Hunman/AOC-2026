#include "day4.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <functional>
#include <ranges>

using InputType = Day4::InputType;
using OutputType = Day4::OutputType;

InputType Day4::getInput() {
    std::ifstream in{getInputPath()};

    InputType lines;
    for (std::string line; std::getline(in, line);) {
        lines.emplace_back(line);
    }

    return lines;
}

namespace {
    constexpr char wildcard = '?';

    Day4::OutputType exercise1(const Day4::InnerType &input) {
        for (size_t attemptLength = 1; attemptLength < input.length(); attemptLength++) {
            std::string attempt(attemptLength, wildcard);
            for (size_t i = 0; i < input.length(); i++) {
                char &c = attempt[i % attemptLength];
                const char inspected = input[i];
                if (c == wildcard) {
                    c = inspected;
                    continue;
                }
                if (c != inspected && inspected != wildcard) {
                    goto tryNextLength;
                }
            }

            return attemptLength;
            tryNextLength:
        }

        return input.length();
    }
} // namespace

OutputType Day4::exercise1(const InputType &input) {
    return std::ranges::fold_left(input | std::views::transform(::exercise1), 0uz, std::plus{});
}

OutputType Day4::exercise2(const InputType &input) {
    std::string all = std::ranges::fold_left(input, "", std::plus{});

    return ::exercise1(all);
}
