#include <iostream>

#include "AVLTree.hpp"

int main() {
    const AVLTree<int> tree;

    std::cout << "Size: " << tree.getSize() << "\n";
    std::cout << "Height: " << tree.getHeight() << "\n";
    std::cout << "Empty: " << std::boolalpha << tree.isEmpty() << "\n";

    return 0;
}
