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
};

#include "Set.tpp"
