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
