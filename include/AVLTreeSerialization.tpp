#include "ValueIO.hpp"

template<typename T>
void AVLTree<T>::serializeNode(const Node* node, std::ostringstream& out) {
    if (node == nullptr) {
        out << "#";
        return;
    }

    ValueIO::writeValue(out, node->value);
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

    T value = ValueIO::readValue<T>(in);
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
