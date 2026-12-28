#pragma once

#include <random>        // Генератор случайных чисел
#include <string>        // Хранение и обработка строк
#include "Student.hpp"

class DataGenerator {
private:
    std::mt19937 engine;

public:
    explicit DataGenerator(unsigned int seed);
    void setSeed(unsigned int seed);

    // При равных границах возвращаем границу без изменения состояния.
    int generateInt(int min, int max);             // [min, max]
    double generateDouble(double min, double max); // [min, max)

    std::string generateString(int minLength, int maxLength);
    Student generateStudent(unsigned int minId, unsigned int maxId);
};
