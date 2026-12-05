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

    void testExercise1Compiletime1() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "#...#...............#...#";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise1Compiletime2() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = ".#..#...........#..#.....";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise1Compiletime3() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "...........##...##.......";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise1Compiletime4() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "#.###.##.###.##.#.#..##.#";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise1Compiletime5() {
        constexpr size_t dimensions = 4;
        constexpr std::string_view input = "#..#.##..##.#..#";
        constexpr uint64_t expected = 2;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise1Compiletime6() {
        constexpr size_t dimensions = 7;
        constexpr std::string_view input = "#...#...........#...#.......#...#...........#...#";
        constexpr uint64_t expected = 2;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise1Compiletime7() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = ".##...##.#.....#.##...##.";
        constexpr uint64_t expected = 2;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise1Compiletime8() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "#.#.#.....#.#.#.....#.#.#";
        constexpr uint64_t expected = 5;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime9() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "#########################";
        constexpr uint64_t expected = 30;

        constexpr auto output = Day3::exercise1(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime1() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "#...#...............#...#";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime2() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = ".#.......#.....#.......#.";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime3() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "..#.......#...#.......#..";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime4() {
        constexpr size_t dimensions = 7;
        constexpr std::string_view input = "....#.........#...................#.........#....";
        constexpr uint64_t expected = 1;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime5() {
        constexpr size_t dimensions = 7;
        constexpr std::string_view input = "#..#..#..............#..#..#..............#..#..#";
        constexpr uint64_t expected = 6;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime6() {
        constexpr size_t dimensions = 7;
        constexpr std::string_view input = "..#........#...#....#...#...#....#...#........#..";
        constexpr uint64_t expected = 6;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime7() {
        constexpr size_t dimensions = 5;
        constexpr std::string_view input = "#.###.##.###.##.#.#..##.#";
        constexpr uint64_t expected = 5;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }

    void testExercise2Compiletime8() {
        constexpr size_t dimensions = 7;
        constexpr std::string_view input = "#################################################";
        constexpr uint64_t expected = 196;

        constexpr auto output = Day3::exercise2(Day3::Forest{dimensions, input});
        assertThat(EXPRESSION(output)).equals(expected);
    }
};

TESTIKLES_REGISTER(Day3Test);

int main() {
    return runAll();
}
