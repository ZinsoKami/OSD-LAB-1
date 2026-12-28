#pragma once

#include <cstddef>       // Размеры и счётчики (size_t)
#include <vector>        // Хранение последовательности значений

class BenchmarkData {
public:
    enum class Order { Ascending, Descending, Random };

    // Уникальные ключи от offset + 1 до offset + size включительно.
    static std::vector<int> sequence(std::size_t size, Order order,
                                     unsigned int seed, std::size_t offset = 0);

    // Для поиска и удаления берём ключи из исходной уникальной последовательности.
    static std::vector<int> sample(const std::vector<int>& values,
                                   std::size_t count, unsigned int seed);
};
