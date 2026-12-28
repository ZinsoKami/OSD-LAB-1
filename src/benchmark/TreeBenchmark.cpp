#include "benchmark/TreeBenchmark.hpp"
#include "benchmark/Benchmark.hpp"
#include "benchmark/BenchmarkData.hpp"
#include "AVLTree.hpp"

#include <algorithm>     // Ограничение числа запросов
#include <limits>        // Границы числовых типов
#include <optional>      // Создание копии внутри замера
#include <stdexcept>     // Исключения при ошибках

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

// Каждый эксперимент возвращает время одного повтора без подготовки и проверки.
template<typename Experiment>
BenchmarkResult measureSeries(const Tree& tree, const char* operation, const char* scenario,
                              std::size_t count, std::size_t repeats, Experiment experiment) {
    std::vector<double> times;
    times.reserve(repeats);
    for (std::size_t i = 0; i < repeats; ++i) {
        times.push_back(experiment());
    }
    return {"AVLTree", operation, scenario, tree.getSize(), count,
            Benchmark::median(times), tree.getHeight()};
}

BenchmarkResult measureUpdate(const Tree& tree, const std::vector<int>& keys,
                              bool inserting, std::size_t repeats) {
    return measureSeries(tree, inserting ? "Insert" : "Remove", "Random",
                         keys.size(), repeats, [&] {
        Tree copy = tree;
        double time = Benchmark::measure([&] {
            if (inserting) {
                for (int key : keys) copy.insert(key);
            } else {
                for (int key : keys) copy.remove(key);
            }
        });
        auto expected = inserting ? tree.getSize() + keys.size() : tree.getSize() - keys.size();
        if (copy.getSize() != expected) {
            throw std::logic_error("Ошибка изменения размера дерева");
        }
        for (int key : keys) {
            if (copy.contains(key) != inserting) {
                throw std::logic_error("Неверный состав дерева после изменения");
            }
        }
        return time;
    });
}

void measureWholeTree(std::vector<BenchmarkResult>& results, const Tree& tree,
                      std::size_t repeats) {
    const long long n = static_cast<long long>(tree.getSize());
    const long long expectedSum = n * (n + 1); // 2 + 4 + ... + 2n

    results.push_back(measureSeries(tree, "Traverse", "LNR", 1, repeats, [&] {
        std::size_t visited = 0;
        double time = Benchmark::measure([&] {
            tree.traverse("ЛКП", [&](int) { ++visited; });
        });
        if (visited != tree.getSize()) throw std::logic_error("Ошибка обхода");
        return time;
    }));

    results.push_back(measureSeries(tree, "Copy", "Deep", 1, repeats, [&] {
        // Создаём копию внутри замера, уничтожаем после проверки.
        std::optional<Tree> copy;
        double time = Benchmark::measure([&] { copy.emplace(tree); });
        if (copy->getHeight() != tree.getHeight() || !copy->containsSubtree(tree)) {
            throw std::logic_error("Ошибка копирования дерева");
        }
        return time;
    }));

    results.push_back(measureSeries(tree, "Map", "DivideByTwo", 1, repeats, [&] {
        Tree result;
        double time = Benchmark::measure([&] {
            result = tree.map([](int x) { return x / 2; });
        });
        int index = 0;
        result.traverse("ЛКП", [&](int x) {
            if (x != ++index) throw std::logic_error("Ошибка map");
        });
        if (index != n) throw std::logic_error("Неверное число элементов после map");
        return time;
    }));

    results.push_back(measureSeries(tree, "Where", "MultipleOfFour", 1, repeats, [&] {
        Tree result;
        double time = Benchmark::measure([&] {
            result = tree.where([](int x) { return x % 4 == 0; });
        });
        int index = 0;
        result.traverse("ЛКП", [&](int x) {
            if (x != 4 * ++index) throw std::logic_error("Ошибка where");
        });
        if (index != n / 2) throw std::logic_error("Неверное число элементов после where");
        return time;
    }));

    results.push_back(measureSeries(tree, "Reduce", "Sum", 1, repeats, [&] {
        long long sum = 0;
        double time = Benchmark::measure([&] {
            sum = tree.reduce([](int x, long long acc) { return acc + x; }, 0LL);
        });
        if (sum != expectedSum) throw std::logic_error("Ошибка суммирования");
        return time;
    }));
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
    results.push_back(measureUpdate(tree, keys, true, repeats));
    for (int& key : keys) ++key;
    results.push_back(measureUpdate(tree, keys, false, repeats));
    measureWholeTree(results, tree, repeats);
    return results;
}
