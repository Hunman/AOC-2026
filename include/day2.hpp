#pragma once

#include "framework.hpp"

#include <cstdint>
#include <string>

class Day2: public Day<2> {
public:
    using InputType = std::string;
    using OutputType = uint64_t;

    static InputType getInput();

    static OutputType exercise1(const InputType &input);
    static OutputType exercise2(const InputType &input);
};
