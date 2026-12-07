#pragma once

#include "framework.hpp"

#include <algorithm>
#include <cstdint>
#include <functional>
#include <numeric>
#include <vector>

class Day5: public Day<5> {
public:
    struct Button {
        using Callback = uint64_t (*)(uint64_t, uint8_t, uint8_t);

        Callback onPress;
        uint8_t a, b;

        constexpr uint64_t press(const uint64_t value) const {
            return onPress(value, a, b);
        }
    };

#if __has_embed("day5.txt") == __STDC_EMBED_FOUND__
    static consteval auto getConstInput() {
        // clang-format off
        static constexpr char bytes[] = {
            #embed "day5.txt"

        };
        // clang-format on

        constexpr size_t lineCount = std::ranges::count(bytes, ' ') + 1;
        std::array<Button, lineCount> buttons;

        const char *pos = std::begin(bytes);
        for (size_t i = 0; i < lineCount; i++) {
            auto eol = std::string_view{pos, std::end(bytes)}.find_first_of(' ');
            buttons[i] = parseButton(std::string_view{pos, eol});
            pos += eol + 1; // +1 so the next line won't start at the ` `
        }

        return buttons;
    }
#endif

    class Microwave {
    public:
        Microwave() = delete;

        static constexpr uint64_t append(uint64_t value, uint8_t input, uint8_t = 0) {
            [[assume(input < 10)]];
            return value * 10 + input;
        }

        static constexpr uint64_t multiply(uint64_t value, uint8_t input, uint8_t = 0) {
            [[assume(input < 10)]];
            return value * input;
        }

        static constexpr uint64_t divide(uint64_t value, uint8_t input, uint8_t = 0) {
            [[assume(input < 10 && input != 0)]];
            return value / input;
        }

        static constexpr uint64_t replace(uint64_t value, uint8_t a, uint8_t b) {
            [[assume(a < 10 && b < 10)]];

            uint64_t ret = 0, place = 1;
            do {
                uint64_t d = value % 10;
                ret += (d == a ? b : d) * place;

                value /= 10;
                place *= 10;
            } while (value > 0);

            return ret;
        }

        static constexpr uint64_t oct(uint64_t value, uint8_t = 0, uint8_t = 0) {
            return [](this auto recurse, const uint64_t value) -> uint64_t {
                if (value == 0) {
                    return 0;
                }

                auto remainder = value % 8;
                return recurse(value / 8) * 10 + remainder;
            }(value);
        }

        static constexpr uint64_t backspace(uint64_t value, uint8_t = 0, uint8_t = 0) {
            return value / 10;
        }
    };

    using OutputType = uint64_t;
    using InputType = std::span<const Button>;
    using RuntimeInputType = std::vector<Button>;

    static constexpr Button parseButton(const std::string_view input) {
        if (input[1] == '*') {
            const uint8_t buttonValue = static_cast<uint8_t>(input[2] - '0');
            return {.onPress = Microwave::multiply, .a = buttonValue, .b = 0};
        }
        if (input[1] == '/') {
            const uint8_t buttonValue = static_cast<uint8_t>(input[2] - '0');
            return {.onPress = Microwave::divide, .a = buttonValue, .b = 0};
        }
        if (input[2] == '-' && input[3] == '>') {
            const std::array buttonValues{static_cast<uint8_t>(input[1] - '0'), static_cast<uint8_t>(input[4] - '0')};
            return {.onPress = Microwave::replace, .a = buttonValues[0], .b = buttonValues[1]};
        }
        if (input.substr(1, 3) == "oct") {
            return {.onPress = Microwave::oct, .a = 0, .b = 0};
        }
        if (input.substr(1, 4) == "bksp") {
            return {.onPress = Microwave::backspace, .a = 0, .b = 0};
        }
        const uint8_t buttonValue = static_cast<uint8_t>(input[1] - '0');
        return {.onPress = Microwave::append, .a = buttonValue, .b = 0};
    }

    static RuntimeInputType getInput();

    static constexpr OutputType exercise1(const InputType &input) {
        std::vector<uint64_t> results;
        size_t n1 = input.size(), n2 = n1 * n1, n3 = n2 * n1;
        results.reserve(n1 + n2 + n3);

        for (size_t i = 0; i < n1; i++) {
            uint64_t one = input[i].press(0);
            results.push_back(one);

            for (size_t j = 0; j < n1; j++) {
                uint64_t two = input[j].press(one);
                results.push_back(two);

                for (size_t k = 0; k < n1; k++) {
                    uint64_t three = input[k].press(two);
                    results.push_back(three);
                }
            }
        }

        std::ranges::sort(results);
        auto uniques = std::unique(results.begin(), results.end());
        return std::accumulate(results.begin(), uniques, 0uz, std::plus{});
    }

    static constexpr OutputType exercise2(const InputType &input) {
        constexpr uint64_t limit = 10'000;

        std::array<bool, limit> processed{false};
        std::vector<uint64_t> queue;
        queue.reserve(limit);
        queue.push_back({0});

        while (!queue.empty()) {
            uint64_t value = queue.back();
            queue.pop_back();

            if (processed[value]) {
                continue;
            }
            processed[value] = true;

            for (const auto &button: input) {
                const auto postPress = button.press(value);
                if (postPress >= limit || processed[postPress]) {
                    continue;
                }

                queue.push_back(postPress);
            }
        }

        uint64_t sum = 0;
        for (size_t i = 0; i < processed.size(); i++) {
            if (processed[i]) {
                sum += i;
            }
        }

        return sum;
    }
};
