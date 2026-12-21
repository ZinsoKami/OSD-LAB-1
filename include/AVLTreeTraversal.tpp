template<typename T>
template<typename Visitor>
void AVLTree<T>::visitStructure(Visitor visit) const {
    std::string path;
    visitBranch(root, path, visit);
}

template<typename T>
template<typename Visitor>
void AVLTree<T>::visitBranch(const Node* node, std::string& path, Visitor& visit) {
    if (node == nullptr) {
        return;
    }

    visit(node->value, std::as_const(path), node->height, node->right != nullptr);
    path.push_back('L');
    visitBranch(node->left, path, visit);
    path.back() = 'R';
    visitBranch(node->right, path, visit);
    path.pop_back();
}
