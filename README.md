# Advent of Code 2026

Solutions in C++26.

```sh
scripts/new-day.sh 1
cmake -B cmake-build-release -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build-release
cmake-build-release/day1
ctest --test-dir cmake-build-release --output-on-failure
```

Puzzle inputs go in `input/dayN.txt` and are not committed.
