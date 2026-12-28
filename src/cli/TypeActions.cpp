#include "cli/TypeActions.hpp"

#include <limits>        // Границы числовых типов
#include <stdexcept>     // Исключения при ошибках

int TypeActions<int>::readValue(ConsoleInput& input, ConsoleOutput&) {
    return input.readInt("Целое число > ");
}

double TypeActions<double>::readValue(ConsoleInput& input, ConsoleOutput&) {
    return input.readDouble("Вещественное число > ");
}

std::string TypeActions<std::string>::readValue(ConsoleInput& input, ConsoleOutput&) {
    return input.readString("Строка > ");
}

Student TypeActions<Student>::readValue(ConsoleInput& input, ConsoleOutput& screen) {
    unsigned int id = input.readUnsigned("ID > ");
    while (true) {
        auto surname = input.readString("Фамилия > ");
        auto name = input.readString("Имя > ");
        auto patronymic = input.readString("Отчество (можно пропустить) > ");
        if (surname.empty() || name.empty() ||
            (surname + name + patronymic).find_first_of(";,{} \t\r\n\v\f") != std::string::npos) {
            screen.error("Укажите фамилию и имя. В полях ФИО нельзя использовать пробелы и символы ; , { }.");
            continue;
        }
        while (true) {
            auto date = input.readString("Дата рождения (ДД.ММ.ГГГГ) > ");
            try {
                return Student(id, surname, name, patronymic, date);
            } catch (const std::invalid_argument&) {
                screen.error("Проверьте дату рождения.");
            }
        }
    }
}

Range<int> TypeActions<int>::readRange(ConsoleInput& input, ConsoleOutput& screen) {
    while (true) {
        int min = input.readInt("Минимум > ");
        int max = input.readInt("Максимум > ");
        if (min <= max) return {min, max};
        screen.error("Минимум больше максимума.");
    }
}

Range<double> TypeActions<double>::readRange(ConsoleInput& input, ConsoleOutput& screen) {
    while (true) {
        double min = input.readDouble("Минимум > ");
        double max = input.readDouble("Максимум > ");
        if (min > max) screen.error("Минимум больше максимума.");
        else if (min < 0 && max > std::numeric_limits<double>::max() + min)
            screen.error("Слишком широкий диапазон.");
        else return {min, max};
    }
}

Range<int> TypeActions<std::string>::readRange(ConsoleInput& input, ConsoleOutput& screen) {
    while (true) {
        int min = input.readInt("Минимальная длина > ");
        int max = input.readInt("Максимальная длина > ");
        if (min >= 0 && min <= max) return {min, max};
        screen.error("Длины должны удовлетворять условию 0 <= минимум <= максимум.");
    }
}

Range<unsigned int> TypeActions<Student>::readRange(ConsoleInput& input, ConsoleOutput& screen) {
    while (true) {
        auto min = input.readUnsigned("Минимальный ID > ");
        auto max = input.readUnsigned("Максимальный ID > ");
        if (min <= max) return {min, max};
        screen.error("Минимальный ID больше максимального.");
    }
}

int TypeActions<int>::generate(DataGenerator& generator, Range<int> range) {
    return generator.generateInt(range.min, range.max);
}

double TypeActions<double>::generate(DataGenerator& generator, Range<double> range) {
    return generator.generateDouble(range.min, range.max);
}

std::string TypeActions<std::string>::generate(DataGenerator& generator, Range<int> range) {
    return generator.generateString(range.min, range.max);
}

Student TypeActions<Student>::generate(DataGenerator& generator, Range<unsigned int> range) {
    return generator.generateStudent(range.min, range.max);
}
