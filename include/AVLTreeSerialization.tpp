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

template<typename T>
std::string AVLTree<T>::readQuoted(std::istringstream& in) {
    if (in.get() != '"') {
        throw std::invalid_argument("Expected opening quote");
    }

    std::string text;
    char c;
    while (in.get(c)) {
        if (c == '"') return text;
        if (c == '\\') {
            if (!in.get(c) || (c != '"' && c != '\\')) {
                throw std::invalid_argument("Invalid escape sequence");
            }
        }
        text += c;
    }
    throw std::invalid_argument("Missing closing quote");
}

template<typename T>
T AVLTree<T>::readValue(std::istringstream& in) {
    if constexpr (std::is_same_v<T, std::string>) {
        return readQuoted(in);
    } else if constexpr (std::is_same_v<T, char>) {
        std::string text = readQuoted(in);
        if (text.size() != 1) throw std::invalid_argument("Expected one character");
        return text[0];
    } else {
        std::string token;
        if (!(in >> token)) throw std::invalid_argument("Missing value");
        if constexpr (std::is_floating_point_v<T>) {
            if (token == "inf") return INFINITY;
            if (token == "-inf") return -INFINITY;
        }
        if constexpr (std::is_unsigned_v<T>) {
            if (token.front() == '-') throw std::invalid_argument("Negative unsigned key");
        }
        std::istringstream valueStream(token);
        T value{};
        if (!(valueStream >> value) || !valueStream.eof()) {
            throw std::invalid_argument("Invalid tree value");
        }
        return value;
    }
}

template<typename T>
typename AVLTree<T>::Node* AVLTree<T>::deserializeNode(
    std::istringstream& in, std::size_t& count,
    const T* lower, const T* upper, int depth
) {
    if (depth > 0 && std::string_view(" \t\n\r\f\v").find(in.peek()) == std::string_view::npos) {
        throw std::invalid_argument("Expected whitespace between nodes");
    }
    in >> std::ws;
    if (in.eof()) throw std::invalid_argument("Missing subtree");

    // Защита от слишком глубокой рекурсии при чтении повреждённой строки.
    if (depth > 128) throw std::invalid_argument("Tree too deep");

    if (in.peek() == '#') {
        in.get();
        return nullptr;
    }

    T value = readValue(in);
    validateValue(value);
    if ((lower && !(*lower < value)) || (upper && !(value < *upper))) {
        throw std::invalid_argument("Invalid BST order");
    }
    Node* node = new Node(value);
    try {
        node->left = deserializeNode(in, count, lower, &node->value, depth + 1);
        node->right = deserializeNode(in, count, &node->value, upper, depth + 1);
        updateHeight(node);
        if (std::abs(getBalanceFactor(node)) > 1) {
            throw std::invalid_argument("Unbalanced AVL tree");
        }
    } catch (...) {
        destroyTree(node);
        throw;
    }
    ++count;
    return node;
}

template<typename T>
AVLTree<T> AVLTree<T>::fromString(const std::string& text) {
    std::istringstream in(text);
    AVLTree tree;
    tree.root = deserializeNode(in, tree.size, nullptr, nullptr, 0);
    in >> std::ws;
    if (!in.eof()) throw std::invalid_argument("Extra data after tree");
    return tree;
}
