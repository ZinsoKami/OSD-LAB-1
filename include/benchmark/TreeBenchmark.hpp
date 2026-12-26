#pragma once

#include "benchmark/BenchmarkResult.hpp"
#include <vector>

class TreeBenchmark {
public:
    // Один размер дерева. Возвращает три замера построения и два замера поиска.
    static std::vector<BenchmarkResult> run(std::size_t size, unsigned int seed = 42,
                                            std::size_t repeats = 5,
                                            std::size_t queryCount = 10000);
};
