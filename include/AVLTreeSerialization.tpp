template<typename T>
void AVLTree<T>::writeQuoted(std::ostringstream& out, std::string_view text) {
    out << '"';
    for (char c : text) {
        if (c == '"' || c == '\\') {
            out << '\\';
        }
        out << c;
    }
    out << '"';
}

template<typename T>
void AVLTree<T>::serializeNode(const Node* node, std::ostringstream& out) {
    if (node == nullptr) {
        out << "#";
        return;
    }

    // Кавычки отличают значение "#" от пустой ветви.
    if constexpr (std::is_same_v<T, std::string>) {
        writeQuoted(out, node->value);
    } else if constexpr (std::is_same_v<T, char>) {
        writeQuoted(out, std::string(1, node->value));
    } else {
        out << node->value;
    }

    out << " ";
    serializeNode(node->left, out);
    out << " ";
    serializeNode(node->right, out);
}

template<typename T>
std::string AVLTree<T>::toString() const {
    std::ostringstream out;
    out.precision(17); // Для восстановления 64-битного double.
    serializeNode(root, out);
    return out.str();
}
