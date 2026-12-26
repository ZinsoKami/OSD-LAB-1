#include "benchmark/TreeBenchmark.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>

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
    CHECK(rows.size() == 5);
    const char* scenarios[] = {"Ascending", "Descending", "Random", "Found", "Missing"};
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const auto& row = rows[i];
        CHECK(row.container == "AVLTree" && row.size == 127);
        CHECK(row.operation == (i < 3 ? "Build" : "Search"));
        CHECK(row.scenario == scenarios[i]);
        CHECK(row.operationCount == (i < 3 ? 127 : 25));
        CHECK(row.height && *row.height >= 7 && *row.height <= 9);
        CHECK(std::isfinite(row.medianTimeMs) && row.medianTimeMs >= 0);
    }
    CHECK(rows[0].height == 7 && rows[1].height == 7);
    CHECK(rows[2].height == rows[3].height && rows[3].height == rows[4].height);
    for (const auto& row : TreeBenchmark::run(1)) {
        CHECK(row.operationCount == 1 && row.height == 1);
    }
    expectInvalid(0, 1, 1);
    expectInvalid(10, 0, 1);
    expectInvalid(10, 1, 0);
    expectInvalid(std::numeric_limits<int>::max(), 1, 1);
}
