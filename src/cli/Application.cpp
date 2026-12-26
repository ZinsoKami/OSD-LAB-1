#include "cli/TreeMenu.hpp"
#include "cli/SetMenu.hpp"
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
            case 1: typeMenu(true); break;
            case 2: typeMenu(false); break;
            case 3: benchmarkMenu(); break;
            case 0: return;
        }
    }
}

void Application::typeMenu(bool tree) {
    std::string title = tree ? "AVL-дерево" : "Множество";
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

        auto open = [&](auto sample) {
            using T = decltype(sample);
            auto heading = title + " | " + types[choice - 1];
            if (tree) TreeMenu<T>(input, screen).run(heading);
            else SetMenu<T>(input, screen).run(heading);
        };
        switch (choice) {
            case 1: open(int{}); break;
            case 2: open(double{}); break;
            case 3: open(std::string{}); break;
            case 4: open(Student{}); break;
        }
    }
}

void Application::benchmarkMenu() {
    screen.clear();
    screen.title("Исследование производительности");
    input.readString("Замеры пока недоступны. Enter — назад.");
}
