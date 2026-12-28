#pragma once

#include "benchmark/BenchmarkResult.hpp"
#include <vector>        // Список результатов замеров

class TreeBenchmark {
public:
    // 12 результатов на один размер. Для Insert и Remove указаны исходные размер и высота.
    // Для операций над всем деревом operationCount равен одному вызову.
    static std::vector<BenchmarkResult> run(std::size_t size, unsigned int seed = 42,
                                            std::size_t repeats = 5,
                                            std::size_t queryCount = 10000);
};
