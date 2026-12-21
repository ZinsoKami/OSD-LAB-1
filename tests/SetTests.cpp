#include "Set.hpp"
#include <stdexcept>
#include <utility>

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

int main() {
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
