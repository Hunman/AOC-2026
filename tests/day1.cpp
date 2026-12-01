#include "day1.hpp"

#include <Testikles/Testikles.hpp>

using namespace Testikles;

class Day1Test: public TestCase {
public:
    void testExercise1Runtime() {
        auto output = Day1::exercise1(input);

        assertThat(EXPRESSION(output)).equals(186'276);
    }

    void testExercise2Runtime() {
        auto output = Day1::exercise2(input);

        assertThat(EXPRESSION(output)).equals(193'050);
    }

    void testExercise1Compiletime() {
        constexpr auto output = Day1::exercise1(input);

        assertThat(EXPRESSION(output)).equals(186'276);
    }

    void testExercise2Compiletime() {
        constexpr auto output = Day1::exercise2(input);

        assertThat(EXPRESSION(output)).equals(193'050);
    }

private:
    static constexpr auto input = std::to_array<Day1::LineType>({
        57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43, 76, 43, 78, 57, 45, 57, 76, 43, 43, 76,
    });
};

TESTIKLES_REGISTER(Day1Test);

int main() {
    return runAll();
}
