#include "DataGenerator.hpp"

#include <cmath>         // Проверка и уточнение границ
#include <limits>        // Границы числовых типов
#include <stdexcept>     // Исключения при ошибках

DataGenerator::DataGenerator(unsigned int seed) : engine(seed) {}

void DataGenerator::setSeed(unsigned int seed) {
    engine.seed(seed);
}

int DataGenerator::generateInt(int min, int max) {
    if (min > max) throw std::invalid_argument("Invalid integer range");
    if (min == max) return min;

    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(engine);
}

double DataGenerator::generateDouble(double min, double max) {
    if (!std::isfinite(min) || !std::isfinite(max) || min > max) {
        throw std::invalid_argument("Invalid real range");
    }
    if (min == max) return min;

    // Ширина диапазона должна помещаться в double.
    if (min < 0 && max > std::numeric_limits<double>::max() + min) {
        throw std::invalid_argument("Real range too wide");
    }

    std::uniform_real_distribution<double> distribution(min, max);
    double value = distribution(engine);
    // На очень узком интервале округление может дать саму верхнюю границу.
    return value < max ? value : std::nextafter(max, min);
}

std::string DataGenerator::generateString(int minLength, int maxLength) {
    if (minLength < 0 || minLength > maxLength) {
        throw std::invalid_argument("Invalid string length range");
    }

    int length = generateInt(minLength, maxLength);
    std::string result;
    result.reserve(length);
    for (int i = 0; i < length; ++i) {
        char first = (i == 0) ? 'A' : 'a';
        result += static_cast<char>(generateInt(first, first + 25));
    }
    return result;
}

Student DataGenerator::generateStudent(unsigned int minId, unsigned int maxId) {
    if (minId > maxId) throw std::invalid_argument("Invalid student ID range");

    // В каждой таблице строка 0 содержит мужские формы, строка 1 — женские.
    static const char* const surnames[2][5] = {
        {"Иванов", "Петров", "Сидоров", "Смирнов", "Кузнецов"},
        {"Иванова", "Петрова", "Сидорова", "Смирнова", "Кузнецова"}
    };
    static const char* const names[2][5] = {
        {"Иван", "Андрей", "Михаил", "Пётр", "Алексей"},
        {"Анна", "Мария", "Ольга", "Елена", "Дарья"}
    };
    static const char* const patronymics[2][5] = {
        {"Иванович", "Петрович", "Сергеевич", "Андреевич", "Олегович"},
        {"Ивановна", "Петровна", "Сергеевна", "Андреевна", "Олеговна"}
    };

    std::uniform_int_distribution<unsigned int> ids(minId, maxId);
    unsigned int id = (minId == maxId) ? minId : ids(engine);
    int row = generateInt(0, 1);
    const char* surname = surnames[row][generateInt(0, 4)];
    const char* name = names[row][generateInt(0, 4)];
    const char* patronymic = patronymics[row][generateInt(0, 4)];

    int year = generateInt(2000, 2007);
    int month = generateInt(1, 12);
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) days[1] = 29;
    int day = generateInt(1, days[month - 1]);

    auto twoDigits = [](int number) {
        return (number < 10 ? "0" : "") + std::to_string(number);
    };
    std::string date = twoDigits(day) + "." + twoDigits(month) + "." + std::to_string(year);
    return Student(id, surname, name, patronymic, date);
}
