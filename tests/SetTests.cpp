#include "Set.hpp"
#include <stdexcept>
#include <utility>

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

void basic() {
    Set<int> a;
    CHECK(a.isEmpty());
    CHECK(a.getSize() == 0);
    CHECK(!a.remove(4));

    CHECK(a.add(4));
    CHECK(a.add(2));
    CHECK(!a.add(4));
    CHECK(a.getSize() == 2);
    CHECK(a.contains(4));

    Set<int> copy = a;
    CHECK(copy.remove(4));
    CHECK(!copy.contains(4));
    CHECK(copy.getSize() == 1);
    CHECK(a.contains(4));

    Set<int> moved = std::move(copy);
    CHECK(moved.contains(2));
    CHECK(moved.getSize() == 1);

    a.clear();
    CHECK(a.isEmpty());
    CHECK(!a.contains(2));
    CHECK(a.add(2));
}

void operations() {
    Set<int> a, b, reordered, empty;
    for (int x : {1, 2, 3, 4}) a.add(x);
    for (int x : {3, 4, 5, 6}) b.add(x);
    for (int x : {4, 3, 2, 1}) reordered.add(x);

    const auto combined = a.unionWith(b);
    CHECK(combined.getSize() == 6);
    for (int x = 1; x <= 6; ++x) CHECK(combined.contains(x));

    const auto common = a.intersection(b);
    CHECK(common.getSize() == 2 && common.contains(3) && common.contains(4));
    const auto left = a.difference(b);
    CHECK(left.getSize() == 2 && left.contains(1) && left.contains(2));
    const auto right = b.difference(a);
    CHECK(right.getSize() == 2 && right.contains(5) && right.contains(6));
    CHECK(left.intersection(right).isEmpty());

    CHECK(common.isSubsetOf(a));
    CHECK(!a.isSubsetOf(common));
    CHECK(!a.isSubsetOf(b));
    CHECK(!(a == b));
    CHECK(a == reordered);
    CHECK(a == a.unionWith(a));
    CHECK(a.intersection(a) == a);
    CHECK(a.difference(a).isEmpty());
    CHECK(empty.isSubsetOf(a));
    CHECK(empty == Set<int>());
    CHECK(empty.unionWith(a) == a);
    CHECK(a.intersection(empty).isEmpty());
    CHECK(a.difference(empty) == a);
    CHECK(a.getSize() == 4 && b.getSize() == 4);
}

int main() {
    basic();
    operations();
}
