#include "benchmark/SetBenchmark.hpp"
#include "benchmark/Benchmark.hpp"
#include "benchmark/BenchmarkData.hpp"
#include "Set.hpp"

#include <limits>        // Границы числовых типов
#include <stdexcept>     // Исключения при ошибках

namespace {
using IntSet = Set<int>;

IntSet makeSet(std::size_t size, unsigned int seed, std::size_t offset) {
    IntSet result;
    for (int key : BenchmarkData::sequence(size, BenchmarkData::Order::Random, seed, offset)) {
        result.add(key);
    }
    if (result.getSize() != size) throw std::logic_error("Ошибка построения множества");
    return result;
}

// Проверяем весь ожидаемый интервал ключей за один проход по результату.
bool matches(const IntSet& result, std::size_t first, std::size_t count) {
    if (result.getSize() != count) return false;
    auto next = result.reduce([](int key, std::size_t expected) {
        if (static_cast<std::size_t>(key) != expected) {
            throw std::logic_error("Неожиданный ключ в результате операции");
        }
        return expected + 1;
    }, first);
    return next == first + count;
}

template<typename Operation, typename Check>
double measureOperation(std::size_t repeats, Operation operation, Check check) {
    std::vector<double> times;
    times.reserve(repeats);
    for (std::size_t i = 0; i < repeats; ++i) {
        // Результат (Set<int> или bool) живёт до конца повтора.
        decltype(operation()) result{};
        double time = Benchmark::measure([&] { result = operation(); });
        if (!check(result)) throw std::logic_error("Ошибка операции над множествами");
        times.push_back(time);
    }
    return Benchmark::median(times);
}

void measureScenario(std::vector<BenchmarkResult>& rows, const IntSet& b,
                     const char* scenario, std::size_t common, unsigned int seed,
                     std::size_t repeats) {
    const auto n = b.getSize();
    const auto offset = n - common;
    // B = [1, n], A = [offset + 1, offset + n]. Общие ключи идут первыми в A.
    const auto a = makeSet(n, seed, offset);

    auto record = [&](const char* name, auto operation, auto check) {
        double time = measureOperation(repeats, operation, check);
        rows.push_back({"Set", name, scenario, n, 1, time});
    };

    record("Union", [&] { return a.unionWith(b); },
           [&](const IntSet& result) { return matches(result, 1, n + offset); });
    record("Intersection", [&] { return a.intersection(b); },
           [&](const IntSet& result) { return matches(result, offset + 1, common); });
    record("Difference", [&] { return a.difference(b); },
           [&](const IntSet& result) { return matches(result, n + 1, offset); });

    // При одинаковых размерах включение A в B равносильно равенству.
    auto check = [&](bool result) { return result == (common == n); };
    record("Subset", [&] { return a.isSubsetOf(b); }, check);
    record("Equality", [&] { return a == b; }, check);
}
}

std::vector<BenchmarkResult> SetBenchmark::run(std::size_t size, unsigned int seed,
                                               std::size_t repeats) {
    if (size == 0 || repeats == 0) {
        throw std::invalid_argument("Размер и число повторений должны быть положительными");
    }
    if (size > std::numeric_limits<int>::max() / 2) {
        throw std::invalid_argument("Ключи множеств выходят за границы int");
    }
    std::vector<BenchmarkResult> rows;
    const auto b = makeSet(size, seed, 0);
    measureScenario(rows, b, "Disjoint", 0, seed + 1, repeats);
    measureScenario(rows, b, "Half", size / 2, seed + 1, repeats);
    measureScenario(rows, b, "Identical", size, seed + 1, repeats);
    return rows;
}
