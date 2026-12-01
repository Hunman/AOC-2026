#pragma once
#include "stopwatch.hpp"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <format>

template <typename T>
concept CanParseInputCompileTime = requires() {
    []() constexpr {
        return T::getConstInput();
    };
};

template <typename T>
class Framework {
public:
    static void run() {
        std::printf("[Day %zu]\n", T::DAY);

        if (const auto inputPath = T::getInputPath(); !std::filesystem::exists(inputPath)) {
            std::fprintf(stderr, "Missing input file: %s\n", inputPath.c_str());
            std::exit(1);
        }

        StopWatch stopWatch{std::cout};

        printf("Reading input\n");
        auto input = ([&stopWatch]() {
            auto measurer = stopWatch.start();
            return T::getInput();
        })();

        printf("Exercise 1\n");
        auto r1 = ([&stopWatch](const auto &input) {
            auto measurer = stopWatch.start();
            return T::exercise1(input);
        })(input);
        std::cout << "    Result: " << r1 << "\n";

        printf("Exercise 2\n");
        auto r2 = ([&stopWatch](const auto &input) {
            auto measurer = stopWatch.start();
            return T::exercise2(input);
        })(input);
        std::cout << "    Result: " << r2 << "\n";
    }

    static void crun() requires CanParseInputCompileTime<T>
    {
        std::printf("[Day %zu]\n", T::DAY);

        StopWatch stopWatch{std::cout};

        printf("Reading input\n");
        constexpr auto input = T::getConstInput();

        printf("Exercise 1\n");
        auto r1 = ([&input, &stopWatch]() {
            auto measurer = stopWatch.start();
            constexpr auto result = T::exercise1(input);
            return result;
        })();
        std::cout << "    Result: " << r1 << "\n";

        printf("Exercise 2\n");
        auto r2 = ([&input, &stopWatch]() {
            auto measurer = stopWatch.start();
            constexpr auto result = T::exercise2(input);
            return result;
        })();
        std::cout << "    Result: " << r2 << "\n";
    }
};

template <size_t D>
class Day {
public:
    static constexpr auto DAY = D;

    static std::filesystem::path getInputPath() {
        return std::filesystem::path{INPUT_DIRECTORY} / std::format("day{}.txt", D);
    }
};
