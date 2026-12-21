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
    return getNodeHeight(root);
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
typename AVLTree<T>::Node* AVLTree<T>::copyTree(const Node* node, std::size_t& count) {
    if (node == nullptr) {
        return nullptr;
    }

    Node* copy = new Node(node->value);
    copy->height = node->height;

    try {
        copy->left = copyTree(node->left, count);
        copy->right = copyTree(node->right, count);
    } catch (...) {
        // Удаляем только ту часть копии, которую успели построить.
        destroyTree(copy);
        throw;
    }

    ++count;
    return copy;
}

template<typename T>
AVLTree<T>::AVLTree(const AVLTree& other)
    : AVLTree() {
    root = copyTree(other.root, size);
}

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

template<typename T>
void AVLTree<T>::validateValue(const T& value) {
    if constexpr (std::is_floating_point_v<T>) {
        if (std::isnan(value)) {
            throw std::invalid_argument("NaN cannot be used as a tree key");
        }
    }
}

template<typename T>
const typename AVLTree<T>::Node* AVLTree<T>::findNode(const T& value) const {
    validateValue(value);
    const Node* current = root;

    while (current != nullptr) {
        if (value < current->value) {
            current = current->left;
        } else if (current->value < value) {
            current = current->right;
        } else {
            return current;
        }
    }

    return nullptr;
}

template<typename T>
bool AVLTree<T>::contains(const T& value) const {
    return findNode(value) != nullptr;
}

template<typename T>
bool AVLTree<T>::insertNode(Node*& node, const T& value) {
    if (node == nullptr) {
        node = new Node(value);
        return true;
    }

    bool inserted;
    if (value < node->value) {
        inserted = insertNode(node->left, value);
    } else if (node->value < value) {
        inserted = insertNode(node->right, value);
    } else {
        return false;
    }

    // На обратном пути балансируем изменённые поддеревья.
    if (inserted) {
        // BST: updateHeight(node);
        balance(node); // AVL: обновляем высоту и при необходимости выполняем поворот.
    }
    return inserted;
}

template<typename T>
bool AVLTree<T>::insert(const T& value) {
    validateValue(value);
    if (!insertNode(root, value)) {
        return false;
    }
    ++size;
    return true;
}

template<typename T>
typename AVLTree<T>::Node* AVLTree<T>::detachMin(Node*& node) noexcept {
    // В непустом поддереве минимум находится в крайнем левом узле.
    if (node->left == nullptr) {
        Node* minimum = node;
        node = minimum->right;
        minimum->right = nullptr;
        return minimum;
    }

    Node* minimum = detachMin(node->left);
    // BST: updateHeight(node);
    balance(node); // AVL: обновляем высоту и при необходимости выполняем поворот.
    return minimum;
}

template<typename T>
bool AVLTree<T>::removeNode(Node*& node, const T& value) {
    if (node == nullptr) {
        return false;
    }

    if (value < node->value) {
        if (!removeNode(node->left, value)) {
            return false;
        }
    } else if (node->value < value) {
        if (!removeNode(node->right, value)) {
            return false;
        }
    } else {
        Node* old = node;
        if (old->left == nullptr) {
            node = old->right;
        } else if (old->right == nullptr) {
            node = old->left;
        } else {
            // Переносим сам узел, поэтому присваивание значений T не требуется.
            node = detachMin(old->right);
            node->left = old->left;
            node->right = old->right;
        }
        delete old;
    }

    if (node != nullptr) {
        // BST: updateHeight(node);
        balance(node); // AVL: обновляем высоту и при необходимости выполняем поворот.
    }
    return true;
}

template<typename T>
bool AVLTree<T>::remove(const T& value) {
    validateValue(value);
    if (!removeNode(root, value)) {
        return false;
    }
    --size;
    return true;
}
