#include "day1.hpp"

#include <fstream>

using InputType = Day1::InputType;
using OutputType = Day1::OutputType;

InputType Day1::getInput() {
    std::ifstream in{getInputPath()};

    size_t count = 0;
    for (std::string line; std::getline(in, line);) {
        count++;
    }
    in.clear();
    in.seekg(0);

    InputType lines;
    lines.reserve(count);
    for (std::string line; std::getline(in, line);) {
        unsigned long long stoull = std::stoull(line);
        lines.emplace_back(stoull);
    }

    return lines;
}

template <typename comparisonOperator>
static OutputType solve(const InputType &input) {
    auto copy = input;
    std::sort(copy.begin(), copy.end());

    // HACK: Works only because I'm using unsigned numbers, where the minimum happens to be falsy
    constexpr size_t defaultCount = comparisonOperator{}(size_t{0}, std::numeric_limits<size_t>::max())
        ? std::numeric_limits<size_t>::max() // Loses against everything smaller
        : 0; // Loses against everything bigger

    struct Occurance {
        size_t count = defaultCount;
        uint64_t number = 0;
    };

    std::array<Occurance, 4> counts;
    auto comparer = [](const Occurance &a, const Occurance &b) -> bool {
        return comparisonOperator{}(a.count, b.count);
    };

    uint64_t comparing = std::numeric_limits<uint64_t>::max();
    size_t count = defaultCount;
    auto numberChanged = [&]() {
        counts[3] = {.count = count, .number = comparing}; // Known and acceptable off by one error
        std::sort(counts.begin(), counts.end(), comparer);
        count = 0;
    };

    for (size_t i = 0; i < copy.size(); i++) {
        if (comparing == copy[i]) {
            ++count;
            continue;
        }

        numberChanged();
        comparing = copy[i];
    }
    numberChanged();

    return counts[0].number * counts[1].number * counts[2].number;
}

OutputType Day1::exercise1(const InputType &input) {
    return solve<std::greater<>>(input);
}

OutputType Day1::exercise2(const InputType &input) {
    return solve<std::less<>>(input);
}
