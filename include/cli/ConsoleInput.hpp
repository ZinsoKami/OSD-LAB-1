#pragma once

#include <exception>     // Исключение при завершении ввода
#include <iosfwd>        // Объявления потоков
#include <string>        // Хранение и обработка строк

class ConsoleInput {
private:
    std::istream& in;
    std::ostream& out;

    template<typename T>
    T readNumber(const std::string& prompt, const std::string& error);

public:
    // Application сможет завершить все вложенные меню при Ctrl+D.
    struct EndOfInput : std::exception {};

    ConsoleInput();
    ConsoleInput(std::istream& input, std::ostream& output);

    int readInt(const std::string& prompt);
    unsigned int readUnsigned(const std::string& prompt);
    double readDouble(const std::string& prompt);
    std::string readString(const std::string& prompt);
    int readChoice(const std::string& prompt, int min, int max);
    bool readYesNo(const std::string& prompt);
    void waitForEnter();
};
