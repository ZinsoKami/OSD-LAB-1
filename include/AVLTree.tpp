template<typename T>
AVLTree<T>::Node::Node(const T& value)
    : value(value), left(nullptr), right(nullptr), height(1) {}

template<typename T>
AVLTree<T>::AVLTree() noexcept
    : root(nullptr), size(0) {}

template<typename T>
std::size_t AVLTree<T>::getSize() const noexcept {
    return size;
}

template<typename T>
int AVLTree<T>::getHeight() const noexcept {
    return root == nullptr ? 0 : root->height;
}

template<typename T>
bool AVLTree<T>::isEmpty() const noexcept {
    return root == nullptr;
}
