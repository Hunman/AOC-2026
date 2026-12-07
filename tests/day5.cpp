#include "day5.hpp"

#include <Testikles/Testikles.hpp>

using namespace Testikles;

class Day5Test: public TestCase {
public:
    struct UnaryMicrowaveButtonExample {
        uint64_t input;
        uint64_t expected;
    };

    struct BinaryMicrowaveButtonExample {
        std::string_view name;
        uint64_t input;
        uint8_t buttonValue;
        uint64_t expected;
    };

    struct TerniaryMicrowaveButtonExample {
        std::string_view name;
        uint64_t input;
        uint8_t buttonValues[2];
        uint64_t expected;
    };

    std::vector<BinaryMicrowaveButtonExample> getAppendExampleTestCases() {
        return {
            {.name = "0 +3", .input = 0, .buttonValue = 3, .expected = 3},
            {.name = "3 +3", .input = 3, .buttonValue = 3, .expected = 33},
        };
    }

    std::vector<BinaryMicrowaveButtonExample> getMultiplyExampleTestCases() {
        return {
            {.name = "0 *3", .input = 0, .buttonValue = 3, .expected = 0},
            {.name = "123 *3", .input = 123, .buttonValue = 3, .expected = 369},
        };
    }

    std::vector<BinaryMicrowaveButtonExample> getDivideExampleTestCases() {
        return {
            {.name = "118 /7", .input = 118, .buttonValue = 7, .expected = 16},
            {.name = "16 /7", .input = 16, .buttonValue = 7, .expected = 2},
        };
    }

    std::vector<TerniaryMicrowaveButtonExample> getReplaceExampleTestCases() {
        return {
            {.name = "101 1->8", .input = 101, .buttonValues = {1, 8}, .expected = 808},
            {.name = "0 0->8", .input = 0, .buttonValues = {0, 8}, .expected = 8},
            {.name = "123456 2->5", .input = 123456, .buttonValues = {2, 5}, .expected = 153456},
            {.name = "0 2->5", .input = 0, .buttonValues = {2, 5}, .expected = 0},
            {.name = "10 0->5", .input = 10, .buttonValues = {0, 5}, .expected = 15},
        };
    }

    std::vector<UnaryMicrowaveButtonExample> getOctalExampleTestCases() {
        return {
            {.input = 0, .expected = 0},     {.input = 1, .expected = 1},   {.input = 2, .expected = 2},
            {.input = 3, .expected = 3},     {.input = 4, .expected = 4},   {.input = 5, .expected = 5},
            {.input = 6, .expected = 6},     {.input = 7, .expected = 7},   {.input = 8, .expected = 10},
            {.input = 9, .expected = 11},    {.input = 10, .expected = 12}, {.input = 11, .expected = 13},
            {.input = 12, .expected = 14},   {.input = 13, .expected = 15}, {.input = 14, .expected = 16},
            {.input = 15, .expected = 17},   {.input = 16, .expected = 20}, {.input = 17, .expected = 21},
            {.input = 18, .expected = 22},   {.input = 33, .expected = 41}, {.input = 123, .expected = 173},
            {.input = 173, .expected = 255},
        };
    }

    std::vector<UnaryMicrowaveButtonExample> getBackspaceExampleTestCases() {
        return {
            {.input = 26, .expected = 2},
            {.input = 2, .expected = 0},
            {.input = 0, .expected = 0},
        };
    }

    static constexpr const char getAppendExampleTestCasesFunction[] = "getAppendExampleTestCases";
    static constexpr const char appendLabelProperty[] = "name";
    static constexpr const char getMultiplyExampleTestCasesFunction[] = "getMultiplyExampleTestCases";
    static constexpr const char multiplyLabelProperty[] = "name";
    static constexpr const char getDivideExampleTestCasesFunction[] = "getDivideExampleTestCases";
    static constexpr const char divideLabelProperty[] = "name";
    static constexpr const char getReplaceExampleTestCasesFunction[] = "getReplaceExampleTestCases";
    static constexpr const char replaceLabelProperty[] = "name";
    static constexpr const char getOctalExampleTestCasesFunction[] = "getOctalExampleTestCases";
    static constexpr const char octalLabelProperty[] = "input";
    static constexpr const char getBackspaceExampleTestCasesFunction[] = "getBackspaceExampleTestCases";
    static constexpr const char backspaceLabelProperty[] = "input";

    // clang-format off
    [[= Testikles::Provider{getAppendExampleTestCasesFunction} ]]
    [[= Testikles::ProviderName{appendLabelProperty} ]]
    void testMicrowaveAppendButton(BinaryMicrowaveButtonExample e) {
        // clang-format on
        auto output = Day5::Microwave::append(e.input, e.buttonValue);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    // clang-format off
    [[= Testikles::Provider{getMultiplyExampleTestCasesFunction} ]]
    [[= Testikles::ProviderName{multiplyLabelProperty} ]]
    void testMicrowaveMultiplyButton(BinaryMicrowaveButtonExample e) {
        // clang-format on
        auto output = Day5::Microwave::multiply(e.input, e.buttonValue);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    // clang-format off
    [[= Testikles::Provider{getDivideExampleTestCasesFunction} ]]
    [[= Testikles::ProviderName{divideLabelProperty} ]]
    void testMicrowaveDivideButton(BinaryMicrowaveButtonExample e) {
        // clang-format on
        auto output = Day5::Microwave::divide(e.input, e.buttonValue);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    // clang-format off
    [[= Testikles::Provider{getReplaceExampleTestCasesFunction} ]]
    [[= Testikles::ProviderName{replaceLabelProperty} ]]
    void testMicrowaveReplaceButton(TerniaryMicrowaveButtonExample e) {
        // clang-format on
        auto output = Day5::Microwave::replace(e.input, e.buttonValues[0], e.buttonValues[1]);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    // clang-format off
    [[= Testikles::Provider{getOctalExampleTestCasesFunction} ]]
    [[= Testikles::ProviderName{octalLabelProperty} ]]
    void testMicrowaveOctalButton(UnaryMicrowaveButtonExample e) {
        // clang-format on
        auto output = Day5::Microwave::oct(e.input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    // clang-format off
    [[= Testikles::Provider{getBackspaceExampleTestCasesFunction} ]]
    [[= Testikles::ProviderName{backspaceLabelProperty} ]]
    void testMicrowaveBackspaceButton(UnaryMicrowaveButtonExample e) {
        // clang-format on
        auto output = Day5::Microwave::backspace(e.input);

        assertThat(EXPRESSION(output)).equals(e.expected);
    }

    void testExercise1Runtime() {
        auto output = Day5::exercise1(std::vector{
            Day5::parseButton("[9]"),
            Day5::parseButton("[*9]"),
            Day5::parseButton("[/2]"),
            Day5::parseButton("[1->9]"),
            Day5::parseButton("[oct]"),
            Day5::parseButton("[bksp]"),
        });

        assertThat(EXPRESSION(output)).equals(4268);
    }

    void testExercise2Runtime() {
        auto output = Day5::exercise2(std::vector{
            Day5::parseButton("[9]"),
            Day5::parseButton("[*9]"),
            Day5::parseButton("[/2]"),
            Day5::parseButton("[1->9]"),
            Day5::parseButton("[oct]"),
            Day5::parseButton("[bksp]"),
        });

        assertThat(EXPRESSION(output)).equals(35332647);
    }

    void testExercise1Compiletime() {
        constexpr auto output = Day5::exercise1(std::array{
            Day5::parseButton("[9]"),
            Day5::parseButton("[*9]"),
            Day5::parseButton("[/2]"),
            Day5::parseButton("[1->9]"),
            Day5::parseButton("[oct]"),
            Day5::parseButton("[bksp]"),
        });

        assertThat(EXPRESSION(output)).equals(4268);
    }

    void testExercise2Compiletime() {
        constexpr auto output = Day5::exercise2(std::array{
            Day5::parseButton("[9]"),
            Day5::parseButton("[*9]"),
            Day5::parseButton("[/2]"),
            Day5::parseButton("[1->9]"),
            Day5::parseButton("[oct]"),
            Day5::parseButton("[bksp]"),
        });

        assertThat(EXPRESSION(output)).equals(35332647);
    }
};

TESTIKLES_REGISTER(Day5Test);

int main() {
    return runAll();
}
