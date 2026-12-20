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

    static void destroyTree(Node* node) noexcept;
    static Node* copyTree(const Node* node);

public:
    AVLTree() noexcept;
    AVLTree(const AVLTree& other);
    ~AVLTree() noexcept;

    // Присваивание реализуем отдельно через swap.
    AVLTree& operator=(const AVLTree&) = delete;

    std::size_t getSize() const noexcept;
    int getHeight() const noexcept;
    void clear() noexcept;
    bool isEmpty() const noexcept;
};

#include "AVLTree.tpp"
