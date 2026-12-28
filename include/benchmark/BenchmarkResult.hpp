#pragma once

#include <cstddef>       // Размеры и счётчики (size_t)
#include <optional>      // Необязательная высота дерева
#include <string>        // Хранение и обработка строк

struct BenchmarkResult {
    std::string container;
    std::string operation;
    std::string scenario;
    std::size_t size;
    std::size_t operationCount;
    double medianTimeMs; // Медиана времени всей серии в миллисекундах.
    std::optional<int> height = std::nullopt;
};
