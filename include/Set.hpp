#pragma once

#include <cstddef>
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
};

#include "Set.tpp"
