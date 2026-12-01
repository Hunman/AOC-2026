#pragma once

#include "framework.hpp"

#include <cstdint>
#include <vector>

class Day1: public Day<1> {
public:
    using InputType = std::vector<uint64_t>;
    using OutputType = uint64_t;

    static InputType getInput();

    static OutputType exercise1(const InputType &input);
    static OutputType exercise2(const InputType &input);
};
