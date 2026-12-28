#include "benchmark/BenchmarkData.hpp"

#include <algorithm>     // Проверка порядка и состава ключей
#include <limits>        // Границы числовых типов
#include <stdexcept>     // Сигнал об ошибке теста

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

using Data = BenchmarkData;
using Order = Data::Order;

template<typename Function>
void expectInvalid(Function operation) {
    try {
        operation();
    } catch (const std::invalid_argument&) {
        return;
    }
    CHECK(false);
}

int main() {
    CHECK(Data::sequence(0, Order::Random, 42).empty());
    CHECK(Data::sequence(1, Order::Random, 42) == std::vector<int>({1}));
    const auto a = Data::sequence(5, Order::Ascending, 42);
    CHECK(a == std::vector<int>({1, 2, 3, 4, 5}));
    CHECK(Data::sequence(5, Order::Descending, 42) == std::vector<int>({5, 4, 3, 2, 1}));
    CHECK(Data::sequence(5, Order::Ascending, 42, 3) == std::vector<int>({4, 5, 6, 7, 8}));

    const auto original = Data::sequence(10000, Order::Random, 42);
    CHECK(original == Data::sequence(10000, Order::Random, 42));
    CHECK(!std::is_sorted(original.begin(), original.end()));
    auto sorted = original;
    std::sort(sorted.begin(), sorted.end());
    CHECK(sorted == Data::sequence(10000, Order::Ascending, 42));

    auto keys = Data::sample(original, 1000, 17);
    CHECK(keys.size() == 1000);
    CHECK(keys == Data::sample(original, 1000, 17));
    std::sort(keys.begin(), keys.end());
    CHECK(std::adjacent_find(keys.begin(), keys.end()) == keys.end());
    CHECK(std::includes(sorted.begin(), sorted.end(), keys.begin(), keys.end()));
    CHECK(Data::sample({}, 0, 42).empty());
    auto all = Data::sample(a, a.size(), 42);
    std::sort(all.begin(), all.end());
    CHECK(all == a);

    auto missing = Data::sequence(1000, Order::Random, 42, original.size());
    CHECK(*std::min_element(missing.begin(), missing.end()) > sorted.back());
    constexpr std::size_t limit = std::numeric_limits<int>::max();
    CHECK(Data::sequence(1, Order::Ascending, 42, limit - 1).front() == limit);
    expectInvalid([&] { Data::sample(a, 6, 42); });
    expectInvalid([&] { Data::sequence(2, Order::Ascending, 42, limit); });
    expectInvalid([] { Data::sequence(std::size_t(-1), Order::Random, 42); });
}
