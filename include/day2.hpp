#pragma once

#include "framework.hpp"

#include <cstdint>
#include <map>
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
        class Waypoints {
        public:
            constexpr uint8_t stepsToNext(const char c) {
                uint8_t ret = 1; // The robot HAS to move
                while (waypoints[(ret + pos) % waypoints.length()] != c) {
                    ret++;
                }
                pos += ret;
                pos %= static_cast<uint8_t>(waypoints.length());

                return ret;
            }

            constexpr uint64_t walk(const RuntimeInputType program) {
                uint64_t ret = 0;

                for (const auto c: program) {
                    ret += stepsToNext(c);
                }

                return ret;
            }

        private:
            const std::string_view waypoints = "roygbv";
            uint8_t pos = 0;
        } waypoints;

        return waypoints.walk(input);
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
