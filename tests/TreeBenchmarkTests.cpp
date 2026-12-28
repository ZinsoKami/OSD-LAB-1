#include "benchmark/TreeBenchmark.hpp"
#include <cmath>         // Проверка конечности чисел
#include <limits>        // Границы числовых типов
#include <stdexcept>     // Сигнал об ошибке теста

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

void expectInvalid(std::size_t size, std::size_t repeats, std::size_t queries) {
    try {
        TreeBenchmark::run(size, 42, repeats, queries);
    } catch (const std::invalid_argument&) {
        return;
    }
    CHECK(false);
}

int main() {
    auto rows = TreeBenchmark::run(127, 42, 3, 25);
    CHECK(rows.size() == 12);
    const char* operations[] = {"Build", "Build", "Build", "Search", "Search", "Insert",
                                "Remove", "Traverse", "Copy", "Map", "Where", "Reduce"};
    const char* scenarios[] = {"Ascending", "Descending", "Random", "Found", "Missing",
                               "Random", "Random", "LNR", "Deep", "DivideByTwo",
                               "MultipleOfFour", "Sum"};
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const auto& row = rows[i];
        CHECK(row.container == "AVLTree" && row.size == 127);
        CHECK(row.operation == operations[i]);
        CHECK(row.scenario == scenarios[i]);
        CHECK(row.operationCount == (i < 3 ? 127 : i < 7 ? 25 : 1));
        CHECK(row.height && *row.height >= 7 && *row.height <= 9);
        CHECK(std::isfinite(row.medianTimeMs) && row.medianTimeMs >= 0);
    }
    CHECK(rows[0].height == 7 && rows[1].height == 7);
    for (std::size_t i = 3; i < rows.size(); ++i) CHECK(rows[i].height == rows[2].height);
    // Пять повторов с удалением всех узлов, затем операции над исходным деревом.
    auto full = TreeBenchmark::run(32, 7, 5, 100);
    CHECK(full[5].operationCount == 32 && full[6].operationCount == 32);
    CHECK(full.back().size == 32 && full.back().height == full[2].height);
    for (const auto& row : TreeBenchmark::run(1)) {
        CHECK(row.operationCount == 1 && row.height == 1);
    }
    expectInvalid(0, 1, 1);
    expectInvalid(10, 0, 1);
    expectInvalid(10, 1, 0);
    expectInvalid(std::numeric_limits<int>::max(), 1, 1);
}
