#pragma once

#include <algorithm>     // Максимум высот ветвей
#include <cmath>         // Проверка NaN и модуля баланса
#include <cstddef>       // Размеры и счётчики (size_t)
#include <sstream>       // Запись и чтение дерева
#include <stdexcept>     // Исключения при ошибках
#include <string>        // Хранение и обработка строк
#include <string_view>   // Порядок обхода без копирования
#include <type_traits>   // Выбор обработки по типу
#include <utility>       // Перемещение и обмен деревьев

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
    static Node* copyTree(const Node* node, std::size_t& count);
    static void serializeNode(const Node* node, std::ostringstream& out);
    static Node* deserializeNode(std::istringstream& in, std::size_t& count,
                                 const T* lower, const T* upper, int depth);
    static bool sameBranch(const Node* a, const Node* b);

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
    static void visitBranch(const Node* node, std::string_view steps,
                            std::string& path, Visitor& visit);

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

    // Порядок задаётся перестановкой К, Л, П. Во время обхода дерево не изменяем.
    template<typename Visitor>
    void traverse(std::string_view order, Visitor visit) const;

    // КЛП. Для каждого узла передаём значение, путь (L и R), высоту и наличие правой ветви.
    template<typename Visitor>
    void visitStructure(Visitor visit) const;

    template<typename Function>
    AVLTree map(Function transform) const;

    template<typename Predicate>
    AVLTree where(Predicate keep) const;

    // Обход по возрастанию. Сначала передаём элемент, затем накопленный итог.
    template<typename Function, typename R>
    R reduce(Function combine, R accumulator) const;

    AVLTree getSubtree(const T& value) const;
    bool containsSubtree(const AVLTree& other) const;

    // КЛП с маркером # для каждого пустого поддерева.
    std::string toString() const;
    static AVLTree fromString(const std::string& text);

    std::size_t getSize() const noexcept;
    int getHeight() const noexcept;
    void clear() noexcept;
    bool isEmpty() const noexcept;
};

#include "AVLTree.tpp"
#include "AVLTreeBalance.tpp"
#include "AVLTreeTraversal.tpp"
#include "AVLTreeOperations.tpp"
#include "AVLTreeSerialization.tpp"
