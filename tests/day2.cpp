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
    void testExercise2Runtime(Example e) {
        // clang-format on
        auto output = Day2::exercise2(e.input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }
};

TESTIKLES_REGISTER(Day2Test);

int main() {
    return runAll();
}
