#include "day2.hpp"

#include <Testikles/Testikles.hpp>

using namespace Testikles;

class Day2Test: public TestCase {
public:
    struct Example {
        const char *input;
        uint64_t expected;
    };

    std::vector<Example> getExample1TestCases() {
        return {
            {.input = "roygbv", .expected = 11},
            {.input = "vbgyor", .expected = 30},
            {.input = "vvvvvv", .expected = 35},
        };
    }

    static constexpr const char getExample1TestCasesFunction[] = "getExample1TestCases";
    static constexpr const char getExample2TestCasesFunction[] = "getExample2TestCases";
    static constexpr const char labelProperty[] = "input";

    // clang-format off
    [[= Testikles::Provider{getExample1TestCasesFunction} ]]
    [[= Testikles::ProviderName{labelProperty} ]]
    void testExercise1Runtime(Example e) {
        // clang-format on
        auto output = Day2::exercise1(e.input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    std::vector<Example> getExample2TestCases() {
        return {
            {.input = "vrvbvg", .expected = 33},
            {.input = "groovyyoyo", .expected = 55},
            {.input = "roygbvroygbvroygbv", .expected = 103},
        };
    }

    // clang-format off
    [[= Testikles::Provider{getExample2TestCasesFunction} ]]
    [[= Testikles::ProviderName{labelProperty} ]]
    void testExercise2Runtime(const Example e) {
        // clang-format on
        auto output = Day2::exercise2(e.input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    void testExercise1Compiletime() {
        {
            constexpr auto output = Day2::exercise1("roygbv");
            assertThat(EXPRESSION(output)).equals(11);
        }
        {
            constexpr auto output = Day2::exercise1("vbgyor");
            assertThat(EXPRESSION(output)).equals(30);
        }
        {
            constexpr auto output = Day2::exercise1("vvvvvv");
            assertThat(EXPRESSION(output)).equals(35);
        }
    }

    void testExercise2Compiletime() {
        {
            constexpr auto output = Day2::exercise2("vrvbvg");
            assertThat(EXPRESSION(output)).equals(33);
        }
        {
            constexpr auto output = Day2::exercise2("groovyyoyo");
            assertThat(EXPRESSION(output)).equals(55);
        }
        {
            constexpr auto output = Day2::exercise2("roygbvroygbvroygbv");
            assertThat(EXPRESSION(output)).equals(103);
        }
    }
};

TESTIKLES_REGISTER(Day2Test);

int main() {
    return runAll();
}
