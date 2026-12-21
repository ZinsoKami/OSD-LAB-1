template<typename T>
template<typename Function>
AVLTree<T> AVLTree<T>::map(Function transform) const {
    AVLTree result;
    traverse("ЛКП", [&](const T& value) {
        result.insert(transform(value));
    });
    return result;
}

template<typename T>
template<typename Predicate>
AVLTree<T> AVLTree<T>::where(Predicate keep) const {
    AVLTree result;
    traverse("ЛКП", [&](const T& value) {
        if (keep(value)) {
            result.insert(value);
        }
    });
    return result;
}

template<typename T>
template<typename Function, typename R>
R AVLTree<T>::reduce(Function combine, R accumulator) const {
    traverse("ЛКП", [&](const T& value) {
        accumulator = combine(value, accumulator);
    });
    return accumulator;
}

template<typename T>
AVLTree<T> AVLTree<T>::getSubtree(const T& value) const {
    const Node* start = findNode(value);
    if (start == nullptr) {
        throw std::out_of_range("Корень поддерева не найден");
    }

    AVLTree result;
    result.root = copyTree(start, result.size);
    return result;
}

template<typename T>
bool AVLTree<T>::sameBranch(const Node* a, const Node* b) {
    if (a == nullptr || b == nullptr) {
        return a == b;
    }
    // Эквивалентность ключей определяем так же, как при поиске.
    if (a->value < b->value || b->value < a->value) {
        return false;
    }
    return sameBranch(a->left, b->left) && sameBranch(a->right, b->right);
}

template<typename T>
bool AVLTree<T>::containsSubtree(const AVLTree& other) const {
    if (other.isEmpty()) {
        return true;
    }
    if (other.size > size) {
        return false;
    }

    // Ключи уникальны, поэтому возможный корень только один.
    const Node* start = findNode(other.root->value);
    return sameBranch(start, other.root);
}
