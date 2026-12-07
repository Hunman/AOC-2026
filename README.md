# Advent of Code 2026

[![Tests](https://github.com/Hunman/AOC-2026/actions/workflows/cmake-tests.yml/badge.svg?branch=master)](https://github.com/Hunman/AOC-2026/actions/workflows/cmake-tests.yml)

Solutions in C++26.

## Prerequisites

- Puzzle inputs go in `input/dayN.txt` and are not committed.
- Each input must end with a newline: compile-time parsers such as days 1 and 4 count lines by `\n`, so a missing final newline drops the last line. `.editorconfig` adds it on save.

## Usage
```sh
scripts/new-day.sh 1
cmake -B cmake-build-release -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build-release
cmake-build-release/day1
ctest --test-dir cmake-build-release --output-on-failure
```

## Progress

|  Day  | Runtime | Compile time |
|:-----:|:-------:|:------------:|
| Day 1 |  Works  |    Works     |
| Day 2 |  Works  |    Works     |
| Day 3 |  Works  |  Works[^1]   |
| Day 4 |  Works  |  Works[^2]   |
| Day 5 |  Works  |  Works   |

[^1]: Needs `-fconstexpr-ops-limit=1073741824` (set for `mains/day3.cpp` in `CMakeLists.txt`); part 2's algorithm needs optimising to fit under GCC's default limit.

[^2]: Needs `-fconstexpr-ops-limit=536870912` (set for `mains/day4.cpp` in `CMakeLists.txt`); part 2's algorithm needs optimising to fit under GCC's default limit.
