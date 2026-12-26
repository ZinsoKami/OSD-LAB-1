#pragma once
#include "cli/CollectionMenu.hpp"

template <class T> class SetMenu {
    ConsoleInput& input;
    ConsoleOutput& screen;
    CollectionMenu<T, Set<T>> menu;

    void operations(const Set<T>& a, const Set<T>& b) {
        screen.option(1, "Объединение");
        screen.option(2, "Пересечение");
        screen.option(3, "A минус B");
        screen.option(4, "B минус A");
        screen.option(5, "A входит в B");
        screen.option(6, "B входит в A");
        screen.option(7, "A равно B");
        screen.option(0, "Назад");
        int op = input.readChoice("Операция > ", 0, 7);
        switch (op) {
        case 0:
            return;
        case 1:
            return menu.save(a.unionWith(b));
        case 2:
            return menu.save(a.intersection(b));
        case 3:
            return menu.save(a.difference(b));
        case 4:
            return menu.save(b.difference(a));
        }
        bool answer = op == 5 ? a.isSubsetOf(b) : op == 6 ? b.isSubsetOf(a) : a == b;
        screen.stream() << "Результат: " << (answer ? "да" : "нет") << '\n';
    }

public:
    SetMenu(ConsoleInput& in, ConsoleOutput& out) : input(in), screen(out), menu(in, out) {}
    void run(const std::string& title) {
        menu.run(title, [&](int, const auto& sets, int) { operations(sets[0], sets[1]); });
    }
};
