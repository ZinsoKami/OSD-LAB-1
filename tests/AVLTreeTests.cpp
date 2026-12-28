#include "TreePrinter.hpp"
#include <iostream>      // Консольный ввод и вывод
#include <limits>        // Границы числовых типов
#include <random>        // Генератор случайных чисел
#include <set>           // Эталон для проверки AVL-дерева
#include <sstream>       // Ввод и вывод через строки
#include <vector>        // Хранение последовательности значений

using Tree = AVLTree<int>;

// В отличие от assert, проверки работают и при сборке Release.
#define CHECK(expr) do { if (!(expr)) throw std::runtime_error( \
    std::string("Line ") + std::to_string(__LINE__) + ": " #expr); } while (false)

struct Entry {
    int value;
    std::string path;
    int height;
};

// Читаем снимок КЛП и независимо вычисляем высоты снизу вверх.
int inspect(const std::vector<Entry>& nodes, std::size_t& index,
            const std::string& path, std::vector<int>& sorted) {
    if (index == nodes.size() || nodes[index].path != path) {
        return 0;
    }
    const Entry& node = nodes[index++];
    int left = inspect(nodes, index, path + "L", sorted);
    sorted.push_back(node.value);
    int right = inspect(nodes, index, path + "R", sorted);
    CHECK(std::abs(left - right) <= 1);
    int height = 1 + std::max(left, right);
    CHECK(node.height == height);
    return height;
}

void verify(const Tree& tree, const std::set<int>& expected) {
    std::vector<Entry> nodes;
    tree.visitStructure([&](int value, const std::string& path, int height, bool) {
        nodes.push_back({value, path, height});
    });
    std::size_t index = 0;
    std::vector<int> sorted;
    CHECK(inspect(nodes, index, "", sorted) == tree.getHeight());
    CHECK(index == nodes.size());
    CHECK(tree.getSize() == expected.size());
    CHECK(tree.isEmpty() == expected.empty());
    CHECK(std::equal(sorted.begin(), sorted.end(), expected.begin(), expected.end()));
}

void basic() {
    Tree t;
    verify(t, {});
    CHECK(!t.contains(5) && !t.remove(5));
    CHECK(t.insert(5) && !t.insert(5) && t.contains(5));
    verify(t, {5});
    t.clear();
    t.clear();
    verify(t, {});
    AVLTree<double> d;
    try {
        d.insert(std::numeric_limits<double>::quiet_NaN());
        CHECK(false);
    } catch (const std::invalid_argument&) {
        CHECK(d.isEmpty());
    }
}

void rotations() {
    const int cases[][3] = {{3,2,1}, {1,2,3}, {3,1,2}, {1,3,2}};
    for (const auto& sequence : cases) {
        Tree t;
        for (int x : sequence) CHECK(t.insert(x));
        verify(t, {1,2,3});
        CHECK(t.getHeight() == 2);
    }
    Tree t;
    for (int i = 1; i <= 100; ++i) t.insert(i);
    CHECK(t.getHeight() == 7);
}

void removal() {
    Tree t;
    for (int x : {8,4,12,10,14,11}) t.insert(x);
    std::set<int> ref{4,8,10,11,12,14};
    for (int x : {10,4,12,11,8,14}) {
        CHECK(t.remove(x));
        ref.erase(x);
        verify(t, ref);
        CHECK(!t.remove(x));
    }
    // После удаления правая ветвь выше на 2, у правого потомка BF = 0.
    for (int x : {2,1,4,3,5}) t.insert(x);
    CHECK(t.remove(1));
    verify(t, {2,3,4,5});
}

void ownership() {
    Tree a;
    for (int x : {8,4,12}) a.insert(x);
    Tree b(a), c;
    c.insert(99);
    c = a;
    a.clear();
    verify(b, {4,8,12});
    b.remove(4);
    verify(c, {4,8,12});
    Tree d(std::move(c));
    verify(c, {});
    b = std::move(d);
    verify(d, {});
    verify(b, {4,8,12});
    b.swap(a);
    verify(b, {});
    verify(a, {4,8,12});
}

void randomOperations() {
    std::mt19937 rng(42);
    Tree t;
    std::set<int> ref;
    for (int step = 0; step < 3000; ++step) {
        int x = rng() % 100;
        if (rng() % 2) {
            CHECK(t.insert(x) == ref.insert(x).second);
        } else {
            CHECK(t.remove(x) == (ref.erase(x) != 0));
        }
        CHECK(t.contains(x) == (ref.count(x) != 0));
        verify(t, ref);
    }
}

void printer() {
    Tree t;
    std::ostringstream out;
    printTree(t, out);
    CHECK(out.str() == "(empty)\n");
    t.insert(8);
    t.insert(4);
    t.insert(6);
    out.str("");
    printTree(t, out);
    CHECK(out.str() == "6 [h=2]\n├── L: 4 [h=1]\n└── R: 8 [h=1]\n");
}

void traversal() {
    Tree t;
    int calls = 0;
    t.traverse("ЛКП", [&](int) { ++calls; });
    CHECK(calls == 0);

    for (int x : {8,4,12,2,6,14}) t.insert(x);
    auto checkOrder = [&](const char* order, const std::vector<int>& expected) {
        std::vector<int> actual;
        t.traverse(order, [&](int value) { actual.push_back(value); });
        CHECK(actual == expected);
    };
    checkOrder("КЛП", {8,4,2,6,12,14});
    checkOrder("КПЛ", {8,12,14,4,6,2});
    checkOrder("ЛКП", {2,4,6,8,12,14});
    checkOrder("ПКЛ", {14,12,8,6,4,2});
    checkOrder("ЛПК", {2,6,4,14,12,8});
    checkOrder("ПЛК", {14,12,6,2,4,8});

    for (const char* bad : {"", "ЛК", "ЛЛП", "КЛПП", "КЛХ"}) {
        try {
            t.traverse(bad, [&](int) { ++calls; });
            CHECK(false);
        } catch (const std::invalid_argument&) {
            CHECK(calls == 0);
        }
    }
    verify(t, {2,4,6,8,12,14});
}

void operations() {
    Tree t;
    int calls = 0;
    verify(t.map([&](int x) { ++calls; return x; }), {});
    verify(t.where([&](int) { ++calls; return true; }), {});
    CHECK(t.reduce([&](int x, int s) { ++calls; return x+s; }, 7) == 7);
    CHECK(calls == 0);

    for (int x : {2, 1, 3}) t.insert(x);
    verify(t.map([](int x) { return -x; }), {-3,-2,-1});
    verify(t.map([](int x) { return x % 2; }), {0,1});
    verify(t.where([](int x) { return x > 1; }), {2,3});
    verify(t.where([](int) { return false; }), {});
    auto all = t.where([](int) { return true; });
    all.clear();
    // Пример из задания: f(x,s) = 2x + 3s, начальный итог 4. Получаем 14, 46, 144.
    CHECK(t.reduce([](int x, int s) { return 2*x + 3*s; }, 4) == 144);
    CHECK(t.reduce([](int x, std::string s) {
        return s + std::to_string(x);
    }, std::string{}) == "123");

    try {
        t.map([](int x) {
            if (x == 2) throw std::invalid_argument("test");
            return x;
        });
        CHECK(false);
    } catch (const std::invalid_argument&) {
        verify(t, {1,2,3});
    }
}

void subtrees() {
    Tree t, empty;
    CHECK(t.containsSubtree(empty));
    for (int x : {8,4,12,2,6,10,14,7}) t.insert(x);
    CHECK(t.containsSubtree(empty) && !empty.containsSubtree(t));
    CHECK(t.containsSubtree(t));
    auto whole = t.getSubtree(8);
    CHECK(whole.containsSubtree(t) && t.containsSubtree(whole));
    auto branch = t.getSubtree(4);
    verify(branch, {2,4,6,7});
    CHECK(t.containsSubtree(branch));
    auto leaf = t.getSubtree(7);
    verify(leaf, {7});
    CHECK(t.containsSubtree(leaf));
    CHECK(branch.remove(7));
    CHECK(!t.containsSubtree(branch) && t.contains(7));

    // Те же ключи и корень, но у 4 справа стоит 7 с левым потомком 6.
    Tree different;
    for (int x : {4,2,7,6}) different.insert(x);
    verify(different, {2,4,6,7});
    CHECK(!t.containsSubtree(different));
    Tree absent;
    absent.insert(99);
    CHECK(!t.containsSubtree(absent));
    try {
        t.getSubtree(99);
        CHECK(false);
    } catch (const std::out_of_range&) {
        CHECK(t.getSize() == 8);
    }
    t.clear();
    verify(whole, {2,4,6,7,8,10,12,14});
    verify(branch, {2,4,6});
}

template<typename T>
void expectInvalidTree(const std::string& text) {
    try {
        AVLTree<T>::fromString(text);
    } catch (const std::invalid_argument&) {
        return;
    }
    CHECK(false);
}

void serialization() {
    Tree t;
    CHECK(t.toString() == "#");
    t.insert(8);
    CHECK(t.toString() == "8 # #");
    t.insert(4);
    CHECK(t.toString() == "8 4 # # #");
    for (int x : {12,2,6}) t.insert(x);
    CHECK(t.toString() == "8 4 2 # # 6 # # 12 # #");
    verify(t, {2,4,6,8,12});
    Tree right;
    right.insert(-2);
    right.insert(0);
    CHECK(right.toString() == "-2 # 0 # #");

    AVLTree<std::string> words;
    words.insert("#");
    words.insert("");
    words.insert("a \"b\"\\c");
    CHECK(words.toString() == R"("#" "" # # "a \"b\"\\c" # #)");
    AVLTree<char> symbol;
    symbol.insert('#');
    CHECK(symbol.toString() == "\"#\" # #");

    AVLTree<double> numbers;
    const double x = std::nextafter(1.0, 2.0);
    numbers.insert(x);
    std::istringstream input(numbers.toString());
    double restored = 0;
    CHECK((input >> restored) && restored == x);

    CHECK(Tree::fromString(" # ").isEmpty());
    Tree copy = Tree::fromString(t.toString());
    verify(copy, {2,4,6,8,12});
    CHECK(copy.toString() == t.toString());
    CHECK(Tree::fromString(" -2\n#  0 # # ").toString() == right.toString());
    CHECK(AVLTree<std::string>::fromString(words.toString()).toString() == words.toString());
    CHECK(AVLTree<char>::fromString(symbol.toString()).contains('#'));
    numbers.insert(INFINITY);
    numbers.insert(-INFINITY);
    CHECK(AVLTree<double>::fromString(numbers.toString()).toString() == numbers.toString());

    for (auto text : {"", "# #", "1 #", "1 ##", "1x # #", "1 1 # # #",
                      "8 4 # 9 # # 12 # #", "1 # 2 # 3 # #", "8 4 # # 12 # "}) {
        expectInvalidTree<int>(text);
    }
    expectInvalidTree<std::string>(R"("open # #)");
    expectInvalidTree<std::string>(R"("bad\q" # #)");
    expectInvalidTree<char>(R"("ab" # #)");
    expectInvalidTree<unsigned>("-1 # #");
}

int main(int argc, char** argv) {
    const std::string group = argc == 2 ? argv[1] : "all";
    bool ran = false;
    auto run = [&](const char* name, void (*test)()) {
        if (group == "all" || group == name) {
            test();
            ran = true;
            std::cout << name << " OK\n";
        }
    };
    try {
        run("basic", basic);
        run("rotations", rotations);
        run("removal", removal);
        run("ownership", ownership);
        run("random", randomOperations);
        run("printer", printer);
        run("traversal", traversal);
        run("operations", operations);
        run("subtrees", subtrees);
        run("serialization", serialization);
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
    return ran ? 0 : 2;
}
