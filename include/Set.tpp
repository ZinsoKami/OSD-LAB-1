template<typename T>
bool Set<T>::add(const T& value) {
    return tree.insert(value);
}

template<typename T>
bool Set<T>::remove(const T& value) {
    return tree.remove(value);
}

template<typename T>
bool Set<T>::contains(const T& value) const {
    return tree.contains(value);
}

template<typename T>
std::size_t Set<T>::getSize() const noexcept {
    return tree.getSize();
}

template<typename T>
bool Set<T>::isEmpty() const noexcept {
    return tree.isEmpty();
}

template<typename T>
void Set<T>::clear() noexcept {
    tree.clear();
}

template<typename T>
Set<T> Set<T>::unionWith(const Set& other) const {
    Set result = *this;
    other.tree.traverse("ЛКП", [&](const T& value) {
        result.add(value);
    });
    return result;
}

template<typename T>
Set<T> Set<T>::intersection(const Set& other) const {
    Set result;
    result.tree = tree.where([&](const T& value) {
        return other.contains(value);
    });
    return result;
}

template<typename T>
Set<T> Set<T>::difference(const Set& other) const {
    Set result;
    result.tree = tree.where([&](const T& value) {
        return !other.contains(value);
    });
    return result;
}

template<typename T>
bool Set<T>::isSubsetOf(const Set& other) const {
    if (getSize() > other.getSize()) return false;

    bool subset = true;
    tree.traverse("ЛКП", [&](const T& value) {
        if (subset && !other.contains(value)) {
            subset = false;
        }
    });
    return subset;
}

template<typename T>
bool Set<T>::operator==(const Set& other) const {
    return getSize() == other.getSize() && isSubsetOf(other);
}
