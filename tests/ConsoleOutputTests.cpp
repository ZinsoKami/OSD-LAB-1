#include "cli/ConsoleOutput.hpp"

#include <iostream>      // Потоки консоли
#include <sstream>       // Ввод и вывод через строки
#include <stdexcept>     // Сигнал об ошибке теста
#include <string>        // Хранение и обработка строк

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

void preview(ConsoleOutput& screen) {
    screen.title("ЛАБОРАТОРНАЯ РАБОТА №1");
    screen.option(1, "Работа с AVL-деревом");
    screen.option(2, "Работа с множеством");
    screen.option(3, "Исследование производительности");
    screen.option(0, "Выход");
    screen.separator();
    screen.success("Элемент добавлен.");
    screen.error("Ошибка ввода.");
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--preview") {
        ConsoleOutput screen;
        preview(screen);
        return 0;
    }
    std::ostringstream plain, colored;
    ConsoleOutput screen(plain), ansi(colored, true);
    screen.clear();
    CHECK(plain.str().empty());
    preview(screen);
    CHECK(plain.str().find('\033') == std::string::npos);
    CHECK(plain.str().find("  0. Выход\n") != std::string::npos);
    CHECK(plain.str().find("║" + std::string(14, ' ') + "ЛАБОРАТОРНАЯ РАБОТА №1"
                           + std::string(14, ' ') + "║") != std::string::npos);
    screen.title(std::string(70, 'A'));
    CHECK(plain.str().find("║ " + std::string(70, 'A') + " ║") != std::string::npos);
    ansi.clear();
    preview(ansi);
    CHECK(colored.str().find("\033[2J\033[H\033[36m") == 0);
    CHECK(colored.str().find("\033[32mЭлемент добавлен.\033[0m\n") != std::string::npos);
    CHECK(colored.str().find("\033[31mОшибка ввода.\033[0m\n") != std::string::npos);
}
