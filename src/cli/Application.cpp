#include "cli/Application.hpp"

#include <string>

Application::Application(std::istream& in, std::ostream& out)
    : input(in, out), screen(out) {}

void Application::run() {
    try {
        mainMenu();
    } catch (const ConsoleInput::EndOfInput&) {
        // Ctrl+D завершает программу с любого уровня меню.
    }
    screen.success("Работа завершена.");
}

void Application::mainMenu() {
    while (true) {
        screen.clear();
        screen.title("ЛАБОРАТОРНАЯ РАБОТА №1");
        screen.option(1, "Работа с AVL-деревом");
        screen.option(2, "Работа с множеством");
        screen.option(3, "Исследование производительности");
        screen.option(0, "Выход");
        screen.separator();

        switch (input.readChoice("Ваш выбор > ", 0, 3)) {
            case 1: typeMenu("AVL-дерево"); break;
            case 2: typeMenu("Множество"); break;
            case 3: benchmarkMenu(); break;
            case 0: return;
        }
    }
}

void Application::typeMenu(std::string_view title) {
    const char* types[] = {"int", "double", "string", "Student"};
    while (true) {
        screen.clear();
        screen.title(std::string(title) + " | Тип элементов");
        screen.option(1, "Целые числа (int)");
        screen.option(2, "Вещественные числа (double)");
        screen.option(3, "Строки (string)");
        screen.option(4, "Студенты (Student)");
        screen.option(0, "Назад");
        screen.separator();

        int choice = input.readChoice("Ваш выбор > ", 0, 4);
        if (choice == 0) return;

        // Здесь подключим TreeMenu<T> и SetMenu<T>.
        screen.clear();
        screen.title(std::string(title) + " | " + types[choice - 1]);
        input.readString("Меню операций пока недоступно. Enter — назад.");
    }
}

void Application::benchmarkMenu() {
    screen.clear();
    screen.title("Исследование производительности");
    input.readString("Замеры пока недоступны. Enter — назад.");
}
