#pragma once

#include "framework.hpp"

#include <cstdint>
#include <string_view>
#include <vector>

class Day4: public Day<4> {
public:
    using InnerType = std::string;
    using InputType = std::vector<InnerType>;
    using OutputType = uint64_t;

    static InputType getInput();

    static OutputType exercise1(const InputType &input);
    static OutputType exercise2(const InputType &input);
};
