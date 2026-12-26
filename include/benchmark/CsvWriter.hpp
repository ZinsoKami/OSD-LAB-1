#pragma once

#include "benchmark/BenchmarkResult.hpp"
#include <filesystem>
#include <vector>

class CsvWriter {
public:
    // Один файл на исследование. Повторный вызов заменяет содержимое файла.
    static void write(const std::filesystem::path& path,
                      const std::vector<BenchmarkResult>& results);
};
