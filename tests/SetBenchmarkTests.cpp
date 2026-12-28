#include "benchmark/SetBenchmark.hpp"
#include <cmath>         // Проверка конечности чисел
#include <limits>        // Границы числовых типов
#include <stdexcept>     // Сигнал об ошибке теста

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

void verify(std::size_t size, unsigned seed, std::size_t repeats) {
    auto rows = SetBenchmark::run(size, seed, repeats);
    CHECK(rows.size() == 15);
    const char* operations[] = {"Union", "Intersection", "Difference", "Subset", "Equality"};
    const char* scenarios[] = {"Disjoint", "Half", "Identical"};
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const auto& row = rows[i];
        CHECK(row.container == "Set" && row.size == size);
        CHECK(row.operation == operations[i % 5]);
        CHECK(row.scenario == scenarios[i / 5]);
        CHECK(row.operationCount == 1 && !row.height);
        CHECK(std::isfinite(row.medianTimeMs) && row.medianTimeMs >= 0);
    }
}

void expectInvalid(std::size_t size, std::size_t repeats) {
    try {
        SetBenchmark::run(size, 42, repeats);
    } catch (const std::invalid_argument&) {
        return;
    }
    CHECK(false);
}

int main() {
    verify(1, 42, 1);
    verify(2, 0, 2);
    verify(127, 17, 3);
    verify(128, 42, 5);
    expectInvalid(0, 1);
    expectInvalid(10, 0);
    expectInvalid(std::numeric_limits<int>::max(), 1);
}
