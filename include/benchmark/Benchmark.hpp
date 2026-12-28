#pragma once

#include <chrono>        // Измерение времени операций
#include <vector>        // Времена повторных замеров

class Benchmark {
public:
    // Один вызов операции. Возвращает время в миллисекундах.
    template<typename Function>
    static double measure(Function&& operation) {
        using Clock = std::chrono::steady_clock;

        const auto start = Clock::now();
        operation();
        const auto finish = Clock::now();

        std::chrono::duration<double, std::milli> elapsed = finish - start;
        return elapsed.count();
    }

    static double median(std::vector<double> times);
};
