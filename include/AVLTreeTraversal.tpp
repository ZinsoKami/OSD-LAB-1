template<typename T>
template<typename Visitor>
void AVLTree<T>::traverse(std::string_view order, Visitor visit) const {
    // Кириллица в UTF-8 многобайтовая. Для цикла используем однобайтовые команды.
    std::string_view steps;
    if      (order == "КЛП") steps = "NLR";
    else if (order == "КПЛ") steps = "NRL";
    else if (order == "ЛКП") steps = "LNR";
    else if (order == "ПКЛ") steps = "RNL";
    else if (order == "ЛПК") steps = "LRN";
    else if (order == "ПЛК") steps = "RLN";
    else throw std::invalid_argument("Ожидается перестановка К, Л, П");

    std::string path;
    auto visitValue = [&](const T& value, const std::string&, int, bool) {
        visit(value);
    };
    visitBranch(root, steps, path, visitValue);
}

template<typename T>
template<typename Visitor>
void AVLTree<T>::visitStructure(Visitor visit) const {
    std::string path;
    visitBranch(root, "NLR", path, visit);
}

template<typename T>
template<typename Visitor>
void AVLTree<T>::visitBranch(const Node* node, std::string_view steps,
                             std::string& path, Visitor& visit) {
    if (node == nullptr) {
        return;
    }

    for (char step : steps) {
        if (step == 'N') {
            visit(node->value, std::as_const(path), node->height, node->right != nullptr);
        } else {
            const Node* child = step == 'L' ? node->left : node->right;
            path.push_back(step);
            visitBranch(child, steps, path, visit);
            path.pop_back();
        }
    }
}
