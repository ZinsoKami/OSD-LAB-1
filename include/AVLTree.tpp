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

template<typename T>
void AVLTree<T>::destroyTree(Node* node) noexcept {
    if (node == nullptr) {
        return;
    }

    // ЛПК: удаляем потомков, пока доступны указатели на них.
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

template<typename T>
void AVLTree<T>::clear() noexcept {
    destroyTree(root);
    root = nullptr;
    size = 0;
}

template<typename T>
AVLTree<T>::~AVLTree() noexcept {
    clear();
}

template<typename T>
typename AVLTree<T>::Node* AVLTree<T>::copyTree(const Node* node) {
    if (node == nullptr) {
        return nullptr;
    }

    Node* copy = new Node(node->value);
    copy->height = node->height;

    try {
        copy->left = copyTree(node->left);
        copy->right = copyTree(node->right);
    } catch (...) {
        // Удаляем только ту часть копии, которую успели построить.
        destroyTree(copy);
        throw;
    }

    return copy;
}

template<typename T>
AVLTree<T>::AVLTree(const AVLTree& other)
    : root(copyTree(other.root)), size(other.size) {}

template<typename T>
void AVLTree<T>::swap(AVLTree& other) noexcept {
    std::swap(root, other.root);
    std::swap(size, other.size);
}

template<typename T>
AVLTree<T>& AVLTree<T>::operator=(const AVLTree& other) {
    if (this != &other) {
        AVLTree temp(other);
        swap(temp);
    }
    return *this;
}

template<typename T>
AVLTree<T>::AVLTree(AVLTree&& other) noexcept
    : AVLTree() {
    swap(other);
}

template<typename T>
AVLTree<T>& AVLTree<T>::operator=(AVLTree&& other) noexcept {
    if (this != &other) {
        clear();
        swap(other);
    }
    return *this;
}
