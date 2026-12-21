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
