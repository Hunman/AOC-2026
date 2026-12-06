#pragma once

#include "framework.hpp"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

class Day5: public Day<5> {
public:
    class Microwave {
    public:
        Microwave() = delete;

        static constexpr uint64_t append(uint64_t value, uint8_t input) {
            [[assume(input < 10)]];
            return value * 10 + input;
        }

        static constexpr uint64_t multiply(uint64_t value, uint8_t input) {
            [[assume(input < 10)]];
            return value * input;
        }

        static constexpr uint64_t divide(uint64_t value, uint8_t input) {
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

        static constexpr uint64_t oct(uint64_t value) {
            return [](this auto recurse, const uint64_t value) -> uint64_t {
                if (value == 0) {
                    return 0;
                }

                auto remainder = value % 8;
                return recurse(value / 8) * 10 + remainder;
            }(value);
        }

        static constexpr uint64_t backspace(uint64_t value) {
            return value / 10;
        }
    };

    using OutputType = uint64_t;
    using Button = std::function<OutputType(OutputType)>;
    using InputType = std::vector<Button>;

    static Button parseButton(std::string_view input);
    static InputType getInput();

    static OutputType exercise1(const InputType &input);
    static OutputType exercise2(const InputType &input);
};
