#include "benchmark/Benchmark.hpp"

#include <algorithm>     // Сортировка для поиска медианы
#include <cmath>         // Проверка конечности чисел
#include <stdexcept>     // Исключения при ошибках

double Benchmark::median(std::vector<double> times) {
    if (times.empty()) {
        throw std::invalid_argument("Нет результатов измерений");
    }
    for (double time : times) {
        if (!std::isfinite(time) || time < 0) {
            throw std::invalid_argument("Некорректное время измерения");
        }
    }

    std::sort(times.begin(), times.end());
    const auto middle = times.size() / 2;
    if (times.size() % 2 == 1) {
        return times[middle];
    }

    // Среднее двух центральных значений без переполнения их суммы.
    const double left = times[middle - 1];
    const double right = times[middle];
    return left + (right - left) / 2.0;
}
