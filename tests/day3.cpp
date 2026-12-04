#include "day3.hpp"

#include <Testikles/Testikles.hpp>

using namespace Testikles;

class Day3Test: public TestCase {
public:
    struct Example {
        const char *input;
        size_t dimensions;
        uint64_t expected;
    };

    std::vector<Example> getExample1TestCases() {
        return {
            {.input = "#...#...............#...#", .dimensions = 5, .expected = 1},
            {.input = ".#..#...........#..#.....", .dimensions = 5, .expected = 1},
            {.input = "...........##...##.......", .dimensions = 5, .expected = 1},
            {.input = "#.###.##.###.##.#.#..##.#", .dimensions = 5, .expected = 1},
            {.input = "#..#.##..##.#..#", .dimensions = 4, .expected = 2},
            {.input = "#...#...........#...#.......#...#...........#...#", .dimensions = 7, .expected = 2},
            {.input = ".##...##.#.....#.##...##.", .dimensions = 5, .expected = 2},
            {.input = "#.#.#.....#.#.#.....#.#.#", .dimensions = 5, .expected = 5},
            {.input = "#########################", .dimensions = 5, .expected = 30},
        };
    }

    static constexpr const char getExample1TestCasesFunction[] = "getExample1TestCases";
    static constexpr const char getExample2TestCasesFunction[] = "getExample2TestCases";
    static constexpr const char labelProperty[] = "input";

    // clang-format off
    [[= Testikles::Provider{getExample1TestCasesFunction} ]]
    [[= Testikles::ProviderName{labelProperty} ]]
    void testExercise1Runtime(const Example &e) {
        // clang-format on
        Day3::Forest input{e.dimensions, e.input};
        auto output = Day3::exercise1(input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    std::vector<Example> getExample2TestCases() {
        return {
            {.input = "#...#...............#...#", .dimensions = 5, .expected = 1},
            {.input = ".#.......#.....#.......#.", .dimensions = 5, .expected = 1},
            {.input = "..#.......#...#.......#..", .dimensions = 5, .expected = 1},
            {.input = "....#.........#...................#.........#....", .dimensions = 7, .expected = 1},

            {.input = "#..#..#..............#..#..#..............#..#..#", .dimensions = 7, .expected = 6},
            {.input = "..#........#...#....#...#...#....#...#........#..", .dimensions = 7, .expected = 6},

            {.input = "#.###.##.###.##.#.#..##.#", .dimensions = 5, .expected = 5},

            {.input = "#################################################", .dimensions = 7, .expected = 196},
        };
    }

    // clang-format off
    [[= Testikles::Provider{getExample2TestCasesFunction} ]]
    [[= Testikles::ProviderName{labelProperty} ]]
    void testExercise2Runtime(const Example &e) {
        // clang-format on
        Day3::Forest input{e.dimensions, e.input};
        auto output = Day3::exercise2(input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }
};

TESTIKLES_REGISTER(Day3Test);

int main() {
    return runAll();
}
