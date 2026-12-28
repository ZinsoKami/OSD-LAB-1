#pragma once

#include <cstddef>       // Размеры и счётчики (size_t)
#include <string>        // Хранение и обработка строк
#include <utility>       // Перемещение значений
#include "AVLTree.hpp"

template<typename T>
class Set {
private:
    AVLTree<T> tree;

public:
    bool add(const T& value);
    bool remove(const T& value);
    bool contains(const T& value) const;

    std::size_t getSize() const noexcept;
    bool isEmpty() const noexcept;
    void clear() noexcept;

    Set unionWith(const Set& other) const;
    Set intersection(const Set& other) const;
    Set difference(const Set& other) const;
    bool isSubsetOf(const Set& other) const;
    bool operator==(const Set& other) const;

    template<typename Function>
    Set map(Function transform) const;

    template<typename Predicate>
    Set where(Predicate keep) const;

    // Обход по возрастанию. Сначала элемент, затем накопленный результат.
    template<typename Function, typename R>
    R reduce(Function combine, R accumulator) const;

    std::string toString() const;
    static Set fromString(const std::string& text);
};

#include "Set.tpp"
