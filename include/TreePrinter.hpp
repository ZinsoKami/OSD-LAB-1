#pragma once

#include <ostream>       // Вывод в поток
#include <string>        // Хранение и обработка строк
#include <vector>        // Данные для отрисовки дерева
#include "AVLTree.hpp"

// Корень сверху. Метки L и R различают ветви даже у узла с одним потомком.
template<typename T>
void printTree(const AVLTree<T>& tree, std::ostream& out) {
    if (tree.isEmpty()) {
        out << "(empty)\n";
        return;
    }

    // Для каждого предка помним, нужно ли продолжить вертикальную линию.
    std::vector<bool> hasRight;
    tree.visitStructure([&](const T& value, const std::string& path,
                            int height, bool right) {
        const auto depth = path.size();
        hasRight.resize(depth);
        for (std::size_t i = 0; i + 1 < depth; ++i) {
            out << (path[i] == 'L' && hasRight[i] ? "│   " : "    ");
        }
        if (depth > 0) {
            const bool more = path.back() == 'L' && hasRight.back();
            out << (more ? "├── " : "└── ") << path.back() << ": ";
        }
        out << value << " [h=" << height << "]\n";
        hasRight.push_back(right);
    });
}
