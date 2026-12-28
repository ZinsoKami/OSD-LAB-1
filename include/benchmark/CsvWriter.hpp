#pragma once

#include "benchmark/BenchmarkResult.hpp"
#include <filesystem>    // Путь к файлу результатов
#include <vector>        // Список результатов замеров

class CsvWriter {
public:
    // Один файл на исследование. Повторный вызов заменяет содержимое файла.
    static void write(const std::filesystem::path& path,
                      const std::vector<BenchmarkResult>& results);
};
