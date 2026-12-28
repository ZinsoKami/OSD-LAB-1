#include "benchmark/CsvWriter.hpp"

#include <cmath>         // Проверка конечности чисел
#include <fstream>       // Запись CSV
#include <iomanip>       // Точность чисел в CSV
#include <limits>        // Границы числовых типов
#include <locale>        // Десятичная точка в CSV
#include <stdexcept>     // Исключения при ошибках

namespace {
void writeField(std::ostream& out, const std::string& text) {
    if (text.find_first_of(",\"\r\n") == std::string::npos) {
        out << text;
        return;
    }

    out << '"';
    for (char c : text) {
        if (c == '"') out << '"'; // Кавычку внутри CSV-поля удваиваем.
        out << c;
    }
    out << '"';
}
}

void CsvWriter::write(const std::filesystem::path& path,
                      const std::vector<BenchmarkResult>& results) {
    // Проверяем все строки до открытия файла на перезапись.
    for (const auto& row : results) {
        if (!std::isfinite(row.medianTimeMs) || row.medianTimeMs < 0 ||
            row.operationCount == 0 || (row.height && *row.height < 0)) {
            throw std::invalid_argument("Некорректный результат измерения");
        }
    }

    if (path.has_parent_path()) {
        std::filesystem::create_directories(path.parent_path());
    }

    std::ofstream out;
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out.open(path);
    out.imbue(std::locale::classic());
    out << std::setprecision(std::numeric_limits<double>::max_digits10);
    out << "container,operation,scenario,size,operations,time_ms,height\n";

    for (const auto& row : results) {
        writeField(out, row.container);
        out << ',';
        writeField(out, row.operation);
        out << ',';
        writeField(out, row.scenario);
        out << ',' << row.size << ',' << row.operationCount << ',' << row.medianTimeMs << ',';
        if (row.height) out << *row.height;
        out << '\n';
    }
    out.close();
}
