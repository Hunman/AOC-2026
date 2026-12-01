#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 1 || ! $1 =~ ^[1-9][0-9]?$ ]]; then
    echo "Usage: $0 <day number>" >&2
    exit 2
fi

day=$1
root=$(cd "$(dirname "$0")/.." && pwd)
header="$root/include/day$day.hpp"
src="$root/src/day$day.cpp"
main="$root/mains/day$day.cpp"
test="$root/tests/day$day.cpp"

for file in "$header" "$src" "$main" "$test"; do
    if [[ -e $file ]]; then
        echo "Refusing to overwrite $file" >&2
        exit 1
    fi
done

cat >"$header" <<EOF
#pragma once

#include "framework.hpp"

#include <cstdint>
#include <string>
#include <vector>

class Day$day: public Day<$day> {
public:
    using InputType = std::vector<std::string>;
    using OutputType = uint64_t;

    static InputType getInput();

    static OutputType exercise1(const InputType &input);
    static OutputType exercise2(const InputType &input);
};
EOF

cat >"$src" <<EOF
#include "day$day.hpp"

#include <fstream>

using InputType = Day$day::InputType;
using OutputType = Day$day::OutputType;

InputType Day$day::getInput() {
    std::ifstream in{getInputPath()};

    InputType lines;
    for (std::string line; std::getline(in, line);) {
        lines.emplace_back(line);
    }

    return lines;
}

OutputType Day$day::exercise1([[maybe_unused]] const InputType &input) {
    return 0;
}

OutputType Day$day::exercise2([[maybe_unused]] const InputType &input) {
    return 0;
}
EOF

mkdir -p "$(dirname "$main")"
cat >"$main" <<EOF
#include "day$day.hpp"

int main() {
    Framework<Day$day>::run();

    return 0;
}
EOF

cat >"$test" <<EOF
#include "day$day.hpp"

#include <Testikles/Testikles.hpp>

using namespace Testikles;

class Day${day}Test: public TestCase {
public:
};

TESTIKLES_REGISTER(Day${day}Test);

int main() {
    return runAll();
}
EOF

echo "Created include/day$day.hpp, src/day$day.cpp, mains/day$day.cpp and tests/day$day.cpp" >&2
echo "Paste your puzzle input into input/day$day.txt" >&2
