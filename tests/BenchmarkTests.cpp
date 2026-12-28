#include "benchmark/Benchmark.hpp"

#include <limits>        // Границы числовых типов
#include <stdexcept>     // Сигнал об ошибке теста
#include <thread>        // Пауза для проверки таймера

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

void expectInvalid(const std::vector<double>& times) {
    try {
        Benchmark::median(times);
    } catch (const std::invalid_argument&) {
        return;
    }
    CHECK(false);
}

int main() {
    int calls = 0;
    double elapsed = Benchmark::measure([&] {
        ++calls;
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    });
    CHECK(calls == 1);
    CHECK(elapsed >= 2.0);

    const std::vector<double> times{12.3, 28.7, 12.1, 12.5, 12.4};
    CHECK(Benchmark::median(times) == 12.4);
    CHECK(times.front() == 12.3);
    CHECK(Benchmark::median({4, 1, 3, 2}) == 2.5);
    CHECK(Benchmark::median({0}) == 0);
    CHECK(Benchmark::median({5, 5}) == 5);
    const double largest = std::numeric_limits<double>::max();
    CHECK(Benchmark::median({largest, largest}) == largest);
    expectInvalid({});
    expectInvalid({1, -2});
    expectInvalid({std::numeric_limits<double>::infinity()});
    expectInvalid({std::numeric_limits<double>::quiet_NaN()});
}
