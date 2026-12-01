#pragma once

#include <chrono>
#include <iostream>

class StopWatch {
public:
    explicit StopWatch(std::ostream &out): out(out) {}

    class Measurer {
    public:
        using Clock = std::chrono::steady_clock;

        Measurer(const Measurer &) = delete;
        Measurer(Measurer &&) = delete;
        Measurer &operator=(const Measurer &) = delete;
        Measurer &operator=(Measurer &&) = delete;

        explicit Measurer(std::ostream &out): start(Clock::now()), out(out) {}

        ~Measurer() {
            using std::chrono_literals::operator""ms, std::chrono_literals::operator""s;

            auto diff = Clock::now() - start;

            out << "    Ran for: " << std::chrono::duration_cast<std::chrono::microseconds>(diff) << " ≈ " << diff / 1ms
                << "ms ≈ " // almost equivalent form of the above, but
                << diff / 1s << "s.\n"; // using milliseconds and seconds accordingly
        }

    private:
        const Clock::time_point start;
        std::ostream &out;
    };

    [[nodiscard("Store the measurer, dipshit")]]
    Measurer start() const {
        return Measurer{out};
    }

private:
    std::ostream &out;
};
