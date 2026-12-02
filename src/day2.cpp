#include "day2.hpp"

#include <fstream>
#include <map>

using InputType = Day2::InputType;
using OutputType = Day2::OutputType;

InputType Day2::getInput() {
    std::ifstream in{getInputPath()};

    InputType line;
    std::getline(in, line);

    return line;
}

namespace {
    class Waypoints {
    public:
        uint8_t stepsToNext(const char c) {
            uint8_t ret = 1; // The robot HAS to move
            while (waypoints[(ret + pos) % waypoints.length()] != c) {
                ret++;
            }
            pos += ret;
            pos %= static_cast<uint8_t>(waypoints.length());

            return ret;
        }

        uint64_t walk(const std::string &program) {
            uint64_t ret = 0;

            for (const auto c: program) {
                ret += stepsToNext(c);
            }

            return ret;
        }

    private:
        const std::string_view waypoints = "roygbv";
        uint8_t pos = 0;
    };
} // namespace

OutputType Day2::exercise1(const InputType &input) {
    Waypoints waypoints;

    return waypoints.walk(input);
}

OutputType Day2::exercise2(const InputType &input) {
    std::map<char, size_t> counts{
        {'r', 0},
        {'o', 0},
        {'y', 0},
        {'g', 0},
        {'b', 0},
        {'v', 0},
    };

    for (const auto c: input) {
        counts.at(c)++;
    }

    InputType newInput;
    newInput.reserve(input.size());

    for (const auto c: {'r', 'v', 'b', 'g', 'y', 'o'}) {
        newInput.append(counts[c], c);
    }

    Waypoints waypoints;

    return waypoints.walk(newInput);
}
