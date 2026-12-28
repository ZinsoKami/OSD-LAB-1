#include "cli/ConsoleOutput.hpp"

#include <algorithm>     // Расчёт ширины заголовка
#include <cstdlib>       // Чтение TERM и NO_COLOR
#include <iostream>      // Стандартный поток вывода
#include <string>        // Хранение и обработка строк
#ifdef __unix__
#include <unistd.h>      // Проверка вывода в терминал
#endif

namespace {
constexpr int width = 50;
constexpr auto cyan = "\033[36m";
constexpr auto green = "\033[32m";
constexpr auto red = "\033[31m";

bool terminalEnabled() {
#ifdef __unix__
    const char* term = std::getenv("TERM");
    return isatty(STDOUT_FILENO) && term && std::string_view(term) != "dumb"
           && !std::getenv("NO_COLOR");
#else
    return false;
#endif
}

std::string repeat(std::string_view symbol, int count) {
    std::string line;
    for (int i = 0; i < count; ++i) line += symbol;
    return line;
}
}

ConsoleOutput::ConsoleOutput() : ConsoleOutput(std::cout, terminalEnabled()) {}

ConsoleOutput::ConsoleOutput(std::ostream& output, bool useAnsi)
    : out(output), ansi(useAnsi) {}

void ConsoleOutput::print(std::string_view text, std::string_view color) {
    if (ansi) out << color;
    out << text;
    if (ansi) out << "\033[0m";
    out << '\n';
}

void ConsoleOutput::clear() {
    if (ansi) out << "\033[2J\033[H" << std::flush;
}

void ConsoleOutput::title(std::string_view text) {
    // Для кириллицы и латиницы считаем первые байты символов UTF-8.
    int length = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) ++length;
    }
    int inner = std::max(width, length + 2);
    int left = (inner - length) / 2;
    int right = inner - length - left;
    std::string border = repeat("═", inner);
    print("╔" + border + "╗", cyan);
    print("║" + std::string(left, ' ') + std::string(text)
          + std::string(right, ' ') + "║", cyan);
    print("╚" + border + "╝", cyan);
}

void ConsoleOutput::separator() {
    out << repeat("─", width + 2) << '\n';
}

void ConsoleOutput::option(int number, std::string_view text) {
    out << "  " << number << ". " << text << '\n';
}

void ConsoleOutput::success(std::string_view text) {
    print(text, green);
}

void ConsoleOutput::error(std::string_view text) {
    print(text, red);
}
