#include "TreePrinter.hpp"
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <sstream>
#include <vector>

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
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
    return ran ? 0 : 2;
}
