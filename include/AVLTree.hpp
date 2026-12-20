#pragma once

#include <cstddef>

template<typename T>
class AVLTree {
private:
    struct Node {
        T value;
        Node* left;
        Node* right;
        int height;

        explicit Node(const T& value);
    };

    Node* root;
    std::size_t size;

public:
    AVLTree() noexcept;

    // Запрещаем поверхностное копирование до реализации глубокой копии.
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    std::size_t getSize() const noexcept;
    int getHeight() const noexcept;
    bool isEmpty() const noexcept;
};

#include "AVLTree.tpp"
