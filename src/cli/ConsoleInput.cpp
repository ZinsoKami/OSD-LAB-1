#include "cli/ConsoleInput.hpp"

#include <cmath>         // Проверка конечности чисел
#include <iostream>      // Консольный ввод и вывод
#include <sstream>       // Разбор введённой строки
#include <stdexcept>     // Исключения при ошибках
#include <type_traits>   // Проверка беззнакового типа

ConsoleInput::ConsoleInput() : ConsoleInput(std::cin, std::cout) {}

ConsoleInput::ConsoleInput(std::istream& input, std::ostream& output)
    : in(input), out(output) {}

std::string ConsoleInput::readString(const std::string& prompt) {
    out << prompt << std::flush;
    std::string line;
    if (!std::getline(in, line)) {
        if (in.eof() && !in.bad()) throw EndOfInput{};
        throw std::runtime_error("Ошибка чтения потока");
    }
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}

template<typename T>
T ConsoleInput::readNumber(const std::string& prompt, const std::string& error) {
    while (true) {
        std::istringstream parser(readString(prompt));
        parser >> std::ws;
        T value;
        char extra;

        // Поток может преобразовать -1 в большое беззнаковое число.
        bool negativeUnsigned = std::is_unsigned_v<T> && parser.peek() == '-';
        if (!negativeUnsigned && (parser >> value) && !(parser >> extra)
            && std::isfinite(value)) {
            return value;
        }
        out << error << '\n';
    }
}

int ConsoleInput::readInt(const std::string& prompt) {
    return readNumber<int>(prompt, "Введите одно целое число.");
}

unsigned int ConsoleInput::readUnsigned(const std::string& prompt) {
    return readNumber<unsigned int>(prompt, "Введите неотрицательное целое число.");
}

double ConsoleInput::readDouble(const std::string& prompt) {
    return readNumber<double>(prompt, "Введите конечное число. Для дробной части используйте точку.");
}

int ConsoleInput::readChoice(const std::string& prompt, int min, int max) {
    if (min > max) throw std::invalid_argument("Неверные границы выбора");
    while (true) {
        int choice = readInt(prompt);
        if (choice >= min && choice <= max) return choice;
        out << "Выберите число от " << min << " до " << max << ".\n";
    }
}

bool ConsoleInput::readYesNo(const std::string& prompt) {
    while (true) {
        std::istringstream parser(readString(prompt + " (да/нет) "));
        std::string answer, extra;
        if ((parser >> answer) && !(parser >> extra)) {
            if (answer == "да" || answer == "Да" || answer == "ДА" ||
                answer == "y" || answer == "Y") return true;
            if (answer == "нет" || answer == "Нет" || answer == "НЕТ" ||
                answer == "n" || answer == "N") return false;
        }
        out << "Ответьте «да» или «нет».\n";
    }
}

void ConsoleInput::waitForEnter() {
    readString("Нажмите Enter для продолжения...");
}
