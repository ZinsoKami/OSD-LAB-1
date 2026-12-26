#pragma once

#include <cstddef>
#include <optional>
#include <string>

struct BenchmarkResult {
    std::string container;
    std::string operation;
    std::string scenario;
    std::size_t size;
    std::size_t operationCount;
    double medianTimeMs; // Медиана времени всей серии в миллисекундах.
    std::optional<int> height = std::nullopt;
};
