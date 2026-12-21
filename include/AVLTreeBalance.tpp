template<typename T>
int AVLTree<T>::getNodeHeight(const Node* node) noexcept {
    return node == nullptr ? 0 : node->height;
}

template<typename T>
void AVLTree<T>::updateHeight(Node* node) noexcept {
    node->height = 1 + std::max(getNodeHeight(node->left), getNodeHeight(node->right));
}

template<typename T>
int AVLTree<T>::getBalanceFactor(const Node* node) noexcept {
    return getNodeHeight(node->left) - getNodeHeight(node->right);
}

template<typename T>
void AVLTree<T>::rotateRight(Node*& node) noexcept {
    Node* pivot = node->left;
    node->left = pivot->right;
    pivot->right = node;

    // Сначала обновляем бывший корень, затем новый.
    updateHeight(node);
    updateHeight(pivot);
    node = pivot;
}

template<typename T>
void AVLTree<T>::rotateLeft(Node*& node) noexcept {
    Node* pivot = node->right;
    node->right = pivot->left;
    pivot->left = node;

    updateHeight(node);
    updateHeight(pivot);
    node = pivot;
}

template<typename T>
void AVLTree<T>::balance(Node*& node) noexcept {
    // Шаг из BST сохранён. Затем проверяем баланс обеих ветвей.
    updateHeight(node);
    const int factor = getBalanceFactor(node);

    if (factor > 1) {
        if (getBalanceFactor(node->left) < 0) {
            rotateLeft(node->left);
        }
        rotateRight(node);
    } else if (factor < -1) {
        if (getBalanceFactor(node->right) > 0) {
            rotateRight(node->right);
        }
        rotateLeft(node);
    }
}
