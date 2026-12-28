#pragma once

#include "benchmark/BenchmarkResult.hpp"
#include <vector>        // Список результатов замеров

class SetBenchmark {
public:
    // size — размер каждого множества. Общих ключей: 0, size / 2 или size.
    static std::vector<BenchmarkResult> run(std::size_t size, unsigned int seed = 42,
                                            std::size_t repeats = 5);
};
