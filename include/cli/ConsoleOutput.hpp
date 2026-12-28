#pragma once

#include <iosfwd>        // Объявления потоков
#include <string_view>   // Чтение текста без копирования

class ConsoleOutput {
private:
    std::ostream& out;
    bool ansi;
    void print(std::string_view text, std::string_view color);

public:
    ConsoleOutput();
    explicit ConsoleOutput(std::ostream& output, bool useAnsi = false);

    std::ostream& stream() { return out; }
    void clear();
    void title(std::string_view text);
    void separator();
    void option(int number, std::string_view text);
    void success(std::string_view text);
    void error(std::string_view text);
};
