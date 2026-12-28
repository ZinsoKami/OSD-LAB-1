#include "benchmark/CsvWriter.hpp"

#include <fstream>       // Чтение CSV для проверки
#include <iterator>      // Чтение файла целиком
#include <limits>        // Границы числовых типов
#include <stdexcept>     // Сигнал об ошибке теста

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

std::string readFile(const std::filesystem::path& path) {
    std::ifstream in(path);
    return std::string(std::istreambuf_iterator<char>(in), {});
}

int main() {
    const auto path = std::filesystem::path("csv_test_output") / "sample.csv";
    const std::string header = "container,operation,scenario,size,operations,time_ms,height\n";
    CsvWriter::write(path, {});
    CHECK(readFile(path) == header);

    BenchmarkResult tree{"AVLTree", "Build", "Random", 10000, 10000, 2.25, 16};
    BenchmarkResult empty{"AVLTree", "Search", "Missing", 0, 1, 0, 0};
    BenchmarkResult set{"Set", "Union", "A, \"Б\"\nC", 100, 1, 0.125};
    CsvWriter::write(path, {tree, empty, set});
    const std::string expected = header +
        "AVLTree,Build,Random,10000,10000,2.25,16\n"
        "AVLTree,Search,Missing,0,1,0,0\n"
        "Set,Union,\"A, \"\"Б\"\"\nC\",100,1,0.125,\n";
    CHECK(readFile(path) == expected);

    auto invalid = [&](BenchmarkResult row) {
        try {
            CsvWriter::write(path, {tree, row});
            CHECK(false);
        } catch (const std::invalid_argument&) {}
        CHECK(readFile(path) == expected);
    };
    auto bad = tree;
    bad.height = -1;
    invalid(bad);
    bad = tree;
    bad.operationCount = 0;
    invalid(bad);
    bad = tree;
    bad.medianTimeMs = std::numeric_limits<double>::quiet_NaN();
    invalid(bad);
    bad.medianTimeMs = -1;
    invalid(bad);

    try {
        CsvWriter::write(path.parent_path(), {tree});
        CHECK(false);
    } catch (const std::ios_base::failure&) {}
}
