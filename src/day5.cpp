#include "day5.hpp"

#include <algorithm>
#include <fstream>
#include <numeric>
#include <queue>

using InputType = Day5::InputType;
using OutputType = Day5::OutputType;

Day5::Button Day5::parseButton(std::string_view input) {
    if (input[1] == '*') {
        const uint8_t buttonValue = static_cast<uint8_t>(input[2] - '0');
        return [buttonValue](const size_t value) {
            return Microwave::multiply(value, buttonValue);
        };
    }
    if (input[1] == '/') {
        const uint8_t buttonValue = static_cast<uint8_t>(input[2] - '0');
        return [buttonValue](const size_t value) {
            return Microwave::divide(value, buttonValue);
        };
    }
    if (input[2] == '-' && input[3] == '>') {
        const std::array buttonValues{static_cast<uint8_t>(input[1] - '0'), static_cast<uint8_t>(input[4] - '0')};
        return [buttonValues](const size_t value) {
            return Microwave::replace(value, buttonValues[0], buttonValues[1]);
        };
    }
    if (input.substr(1, 3) == "oct") {
        return [](const size_t value) {
            return Microwave::oct(value);
        };
    }
    if (input.substr(1, 4) == "bksp") {
        return [](const size_t value) {
            return Microwave::backspace(value);
        };
    }
    const uint8_t buttonValue = static_cast<uint8_t>(input[1] - '0');
    return [buttonValue](const size_t value) {
        return Microwave::append(value, buttonValue);
    };
}

InputType Day5::getInput() {
    std::ifstream in{getInputPath()};

    InputType buttons;
    std::string input{};
    while (in >> input) {
        buttons.push_back(parseButton(input));
    }

    return buttons;
}

OutputType Day5::exercise1(const InputType &input) {
    std::vector<uint64_t> results;
    size_t n1 = input.size(), n2 = n1 * n1, n3 = n2 * n1;
    results.reserve(n1 + n2 + n3);

    for (size_t i = 0; i < n1; i++) {
        uint64_t one = input[i](0);
        results.push_back(one);

        for (size_t j = 0; j < n1; j++) {
            uint64_t two = input[j](one);
            results.push_back(two);

            for (size_t k = 0; k < n1; k++) {
                uint64_t three = input[k](two);
                results.push_back(three);
            }
        }
    }

    std::ranges::sort(results);
    auto uniques = std::unique(results.begin(), results.end());
    return std::accumulate(results.begin(), uniques, 0uz, std::plus{});
}

OutputType Day5::exercise2(const InputType &input) {
    std::vector<bool> processed(10'000, false);
    std::queue<uint64_t> queue({0});

    while (!queue.empty()) {
        uint64_t value = queue.front();
        queue.pop();

        if (processed[value]) {
            continue;
        }
        processed[value] = true;

        for (const auto &button: input) {
            const auto postPress = button(value);
            if (postPress >= 10'000 || processed[postPress]) {
                continue;
            }

            queue.push(postPress);
        }
    }

    uint64_t sum = 0;
    for (size_t i = 0; i < processed.size(); i++) {
        if (processed[i]) {
            sum += i;
        }
    }

    return sum;
}
