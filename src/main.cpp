#include <iostream>

#include "AVLTree.hpp"
#include "TreePrinter.hpp"

int main() {
    AVLTree<int> tree;
    const int values[] = {8, 4, 6, 12, 6};

    std::cout << std::boolalpha;
    for (int value : values) {
        const bool inserted = tree.insert(value);
        std::cout << "insert(" << value << ") = " << inserted
                  << ", size = " << tree.getSize()
                  << ", height = " << tree.getHeight() << "\n";
        printTree(tree, std::cout);
    }

    std::cout << "contains(6) = " << tree.contains(6) << "\n";
    std::cout << "contains(9) = " << tree.contains(9) << "\n";

    const int removals[] = {4, 8, 6, 6, 12};
    for (int value : removals) {
        const bool removed = tree.remove(value);
        std::cout << "remove(" << value << ") = " << removed
                  << ", size = " << tree.getSize()
                  << ", height = " << tree.getHeight() << "\n";
        printTree(tree, std::cout);
    }
    return 0;
}
