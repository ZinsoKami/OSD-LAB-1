#include "benchmark/TreeBenchmark.hpp"
#include "benchmark/Benchmark.hpp"
#include "benchmark/BenchmarkData.hpp"
#include "AVLTree.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace {
using Order = BenchmarkData::Order;
using Tree = AVLTree<int>;

BenchmarkResult measureSearch(const Tree& tree, const std::vector<int>& keys,
                              bool present, std::size_t repeats) {
    std::vector<double> times;
    times.reserve(repeats);
    for (std::size_t i = 0; i < repeats; ++i) {
        std::size_t found = 0;
        double time = Benchmark::measure([&] {
            for (int key : keys) {
                if (tree.contains(key)) ++found;
            }
        });

        // Используем результат поиска и проверяем его за пределами замера.
        if (found != (present ? keys.size() : 0)) {
            throw std::logic_error("Неожиданный результат поиска");
        }
        times.push_back(time);
    }
    return {"AVLTree", "Search", present ? "Found" : "Missing", tree.getSize(),
            keys.size(), Benchmark::median(times), tree.getHeight()};
}

void measureBuild(std::vector<BenchmarkResult>& results, const std::vector<int>& values,
                  const char* scenario, std::size_t repeats, Tree& tree) {
    std::vector<double> times;
    times.reserve(repeats);
    for (std::size_t i = 0; i < repeats; ++i) {
        tree.clear();
        double time = Benchmark::measure([&] {
            for (int value : values) tree.insert(value);
        });
        if (tree.getSize() != values.size()) {
            throw std::logic_error("Неверное количество узлов после построения");
        }
        times.push_back(time);
    }
    results.push_back({"AVLTree", "Build", scenario, tree.getSize(), values.size(),
                       Benchmark::median(times), tree.getHeight()});
}
}

std::vector<BenchmarkResult> TreeBenchmark::run(std::size_t size, unsigned int seed,
                                                std::size_t repeats, std::size_t queryCount) {
    if (size == 0 || repeats == 0 || queryCount == 0) {
        throw std::invalid_argument("Размер, число повторений и запросов должны быть положительными");
    }
    if (size > std::numeric_limits<int>::max() / 2) {
        throw std::invalid_argument("Чётные ключи выходят за границы int");
    }

    std::vector<BenchmarkResult> results;
    Tree tree;
    auto build = [&](Order order, const char* scenario) {
        auto values = BenchmarkData::sequence(size, order, seed);
        // Чётные ключи оставляют промежутки для поиска отсутствующих значений.
        for (int& value : values) value *= 2;
        measureBuild(results, values, scenario, repeats, tree);
    };

    build(Order::Ascending, "Ascending");
    build(Order::Descending, "Descending");
    build(Order::Random, "Random");

    // Оба сценария поиска используют последнее дерево и соседние пары ключей.
    auto keys = BenchmarkData::sample(BenchmarkData::sequence(size, Order::Ascending, seed),
                                      std::min(size, queryCount), seed + 1);
    for (int& key : keys) key *= 2;
    results.push_back(measureSearch(tree, keys, true, repeats));
    for (int& key : keys) --key;
    results.push_back(measureSearch(tree, keys, false, repeats));
    return results;
}
