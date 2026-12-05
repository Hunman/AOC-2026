#include "day4.hpp"

#include <Testikles/Testikles.hpp>

using namespace Testikles;

class Day4Test: public TestCase {
public:
    struct Example {
        std::string_view name;
        Day4::RuntimeInputType input;
        Day4::OutputType expected;
    };

    std::vector<Example> getExample1TestCases() {
        return {
            {.name = "rgbrgbrgbr", .input = {"rgbrgbrgbr"}, .expected = 3},
            {.name = "?rv", .input = {"?rv"}, .expected = 2},
            {.name = "o??v???y", .input = {"o??v???y"}, .expected = 5},
            {.name = "??bg?v??", .input = {"??bg?v??"}, .expected = 4},
            {.name = "??b?????", .input = {"??b?????"}, .expected = 1},
            {.name = "???", .input = {"???"}, .expected = 1},
            {.name = "combined",
             .input = {"rgbrgbrgbr", "?rv", "o??v???y", "??bg?v??", "??b?????", "???"},
             .expected = 16},
        };
    }

    static constexpr const char getExample1TestCasesFunction[] = "getExample1TestCases";
    static constexpr const char getExample2TestCasesFunction[] = "getExample2TestCases";
    static constexpr const char labelProperty[] = "name";

    // clang-format off
    [[= Testikles::Provider{getExample1TestCasesFunction} ]]
    [[= Testikles::ProviderName{labelProperty} ]]
    void testExercise1Runtime(Example e) {
        // clang-format on
        auto output = Day4::exercise1(e.input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    std::vector<Example> getExample2TestCases() {
        return {
            {.name = "combined",
             .input =
                 {"rro??",
                  "?g",
                  "?g???",
                  "??r?????",
                  "??g?",
                  "??",
                  "yy?v?o",
                  "???v",
                  "b?g??",
                  "?y??v?or",
                  "????r?o",
                  "??",
                  "?????",
                  "?r??v?r"},
             .expected = 16},
        };
    }

    // clang-format off
    [[= Testikles::Provider{getExample2TestCasesFunction} ]]
    [[= Testikles::ProviderName{labelProperty} ]]
    void testExercise2Runtime(Example e) {
        // clang-format on
        auto output = Day4::exercise2(e.input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    void testExercise1Compiletime() {
        {
            constexpr auto input = std::to_array<Day4::InnerType>({"rgbrgbrgbr"});
            constexpr Day4::OutputType expected = 3;
            constexpr auto output = Day4::exercise1(input);

            assertThat(EXPRESSION(output)).equals(expected);
        }
        {
            constexpr auto input = std::to_array<Day4::InnerType>({"?rv"});
            constexpr Day4::OutputType expected = 2;
            constexpr auto output = Day4::exercise1(input);

            assertThat(EXPRESSION(output)).equals(expected);
        }
        {
            constexpr auto input = std::to_array<Day4::InnerType>({"o??v???y"});
            constexpr Day4::OutputType expected = 5;
            constexpr auto output = Day4::exercise1(input);

            assertThat(EXPRESSION(output)).equals(expected);
        }
        {
            constexpr auto input = std::to_array<Day4::InnerType>({"??bg?v??"});
            constexpr Day4::OutputType expected = 4;
            constexpr auto output = Day4::exercise1(input);

            assertThat(EXPRESSION(output)).equals(expected);
        }
        {
            constexpr auto input = std::to_array<Day4::InnerType>({"??b?????"});
            constexpr Day4::OutputType expected = 1;
            constexpr auto output = Day4::exercise1(input);

            assertThat(EXPRESSION(output)).equals(expected);
        }
        {
            constexpr auto input = std::to_array<Day4::InnerType>({"???"});
            constexpr Day4::OutputType expected = 1;
            constexpr auto output = Day4::exercise1(input);

            assertThat(EXPRESSION(output)).equals(expected);
        }
        {
            constexpr auto input =
                std::to_array<Day4::InnerType>({"rgbrgbrgbr", "?rv", "o??v???y", "??bg?v??", "??b?????", "???"});
            constexpr Day4::OutputType expected = 16;
            constexpr auto output = Day4::exercise1(input);

            assertThat(EXPRESSION(output)).equals(expected);
        }
    }

    void testExercise2Compiletime() {
        constexpr auto input = std::to_array<Day4::InnerType>(
            {"rro??",
             "?g",
             "?g???",
             "??r?????",
             "??g?",
             "??",
             "yy?v?o",
             "???v",
             "b?g??",
             "?y??v?or",
             "????r?o",
             "??",
             "?????",
             "?r??v?r"}
        );
        constexpr Day4::OutputType expected = 16;
        constexpr auto output = Day4::exercise2(input);

        assertThat(EXPRESSION(output)).equals(expected);
    }
};

TESTIKLES_REGISTER(Day4Test);

int main() {
    return runAll();
}
