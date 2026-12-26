#pragma once
#include "cli/CollectionMenu.hpp"

template <class T> class TreeMenu {
    ConsoleInput& input;
    ConsoleOutput& screen;
    CollectionMenu<T, AVLTree<T>> menu;

    void traverse(const AVLTree<T>& tree) {
        const char* orders[] = {"КЛП", "КПЛ", "ЛКП", "ПКЛ", "ЛПК", "ПЛК"};
        for (int i = 0; i < 6; ++i)
            screen.option(i + 1, orders[i]);
        int choice = input.readChoice("Обход (0 — назад) > ", 0, 6);
        if (!choice) return;
        tree.traverse(orders[choice - 1], [&](const T& value) { screen.stream() << value << " "; });
        screen.stream() << '\n';
    }

public:
    TreeMenu(ConsoleInput& in, ConsoleOutput& out) : input(in), screen(out), menu(in, out) {}
    void run(const std::string& title) {
        menu.run(title, [&](int cmd, const auto& trees, int active) {
            const auto& current = trees[active];
            if (cmd == 7) traverse(current);
            if (cmd == 9) {
                auto root = TypeActions<T>::readValue(input, screen);
                menu.save(current.getSubtree(root));
            }
            if (cmd == 10) {
                screen.stream() << (active ? "A входит в B: " : "B входит в A: ")
                                << (current.containsSubtree(trees[1 - active]) ? "да" : "нет")
                                << '\n';
            }
        });
    }
};
