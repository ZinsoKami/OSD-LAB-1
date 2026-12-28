#include "benchmark/BenchmarkData.hpp"

#include <algorithm>     // Перемешивание и выборка ключей
#include <iterator>      // Добавление ключей в выборку
#include <limits>        // Границы числовых типов
#include <numeric>       // Последовательные ключи (iota)
#include <random>        // Генератор случайных чисел
#include <stdexcept>     // Исключения при ошибках

std::vector<int> BenchmarkData::sequence(std::size_t size, Order order,
                                         unsigned int seed, std::size_t offset) {
    constexpr std::size_t maxKey = std::numeric_limits<int>::max();
    if (offset > maxKey || size > maxKey - offset) {
        throw std::invalid_argument("Ключи выходят за границы int");
    }

    std::vector<int> values(size);
    // Счётчик типа size_t не переполнится после последнего ключа INT_MAX.
    std::iota(values.begin(), values.end(), offset + 1);

    switch (order) {
        case Order::Ascending:
            break;
        case Order::Descending:
            std::reverse(values.begin(), values.end());
            break;
        case Order::Random: {
            std::mt19937 engine(seed);
            std::shuffle(values.begin(), values.end(), engine);
            break;
        }
        default:
            throw std::invalid_argument("Неизвестный порядок ключей");
    }
    return values;
}

std::vector<int> BenchmarkData::sample(const std::vector<int>& values,
                                       std::size_t count, unsigned int seed) {
    if (count > values.size()) {
        throw std::invalid_argument("Размер выборки превышает количество ключей");
    }

    std::vector<int> keys;
    keys.reserve(count);
    std::mt19937 engine(seed);
    std::sample(values.begin(), values.end(), std::back_inserter(keys), count, engine);
    // Перемешиваем и выборку, чтобы запросы не сохраняли порядок вставки.
    std::shuffle(keys.begin(), keys.end(), engine);
    return keys;
}
