#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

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

    static void validateValue(const T& value);
    static int getNodeHeight(const Node* node) noexcept;
    static void updateHeight(Node* node) noexcept;
    static int getBalanceFactor(const Node* node) noexcept;
    static void rotateRight(Node*& node) noexcept;
    static void rotateLeft(Node*& node) noexcept;
    static void balance(Node*& node) noexcept;

    static bool insertNode(Node*& node, const T& value);
    static Node* detachMin(Node*& node) noexcept;
    static bool removeNode(Node*& node, const T& value);
    const Node* findNode(const T& value) const;

    template<typename Visitor>
    static void visitBranch(const Node* node, std::string& path, Visitor& visit);

public:
    AVLTree() noexcept;
    AVLTree(const AVLTree& other);
    AVLTree(AVLTree&& other) noexcept;
    ~AVLTree() noexcept;

    AVLTree& operator=(const AVLTree& other);
    AVLTree& operator=(AVLTree&& other) noexcept;
    void swap(AVLTree& other) noexcept;

    bool contains(const T& value) const;
    bool insert(const T& value);
    bool remove(const T& value);

    // КЛП. Для каждого узла передаём значение, путь (L и R), высоту и наличие правой ветви.
    template<typename Visitor>
    void visitStructure(Visitor visit) const;

    std::size_t getSize() const noexcept;
    int getHeight() const noexcept;
    void clear() noexcept;
    bool isEmpty() const noexcept;
};

#include "AVLTree.tpp"
#include "AVLTreeBalance.tpp"
#include "AVLTreeTraversal.tpp"
