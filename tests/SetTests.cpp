#include "Set.hpp"
#include <stdexcept>     // Сигнал об ошибке теста
#include <utility>       // Перемещение значений
#include <string>        // Хранение и обработка строк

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

void functional() {
    Set<int> a;
    for (int x : {2, -2, 1, 3}) a.add(x);

    auto square = [](int x) { return x * x; };
    auto positive = [](int x) { return x > 0; };
    auto sum = [](int x, int acc) { return acc + x; };

    const auto squares = a.map(square);
    CHECK(squares.getSize() == 3);
    CHECK(squares.contains(1) && squares.contains(4) && squares.contains(9));

    const auto positives = a.where(positive);
    CHECK(positives.getSize() == 3 && !positives.contains(-2));
    CHECK(a.getSize() == 4 && a.contains(-2));
    CHECK(a.reduce(sum, 10) == 14);

    auto append = [](int x, std::string acc) {
        return acc + " " + std::to_string(x);
    };
    CHECK(a.reduce(append, std::string("A")) == "A -2 1 2 3");

    const Set<int> empty;
    CHECK(empty.map(square).isEmpty());
    CHECK(empty.where(positive).isEmpty());
    CHECK(empty.reduce(sum, 10) == 10);
}

template<typename T>
void expectInvalidSet(const std::string& text) {
    try {
        Set<T>::fromString(text);
    } catch (const std::invalid_argument&) {
        return;
    }
    CHECK(false);
}

void serialization() {
    CHECK(Set<int>::fromString(" { } ").toString() == "{}");
    CHECK(Set<int>::fromString("{5}").toString() == "{5}");
    const auto a = Set<int>::fromString(" { 3,1, -2, 1 } ");
    CHECK(a.toString() == "{-2, 1, 3}");
    CHECK(Set<int>::fromString(a.toString()) == a);

    Set<std::string> words;
    words.add("");
    words.add("a, b}");
    words.add("a \"quote\"\\");
    CHECK(Set<std::string>::fromString(words.toString()) == words);
    CHECK(Set<char>::fromString(R"({",", "}"})").getSize() == 2);
    Set<double> numbers;
    numbers.add(1.0000000000000002);
    numbers.add(-0.25);
    CHECK(Set<double>::fromString(numbers.toString()) == numbers);

    for (auto text : {"", "{", "1, 2", "{1", "{,1}", "{1,}", "{1,,2}",
                      "{1 2}", "{2x}", "{} extra", "{1} {2}"}) {
        expectInvalidSet<int>(text);
    }
    expectInvalidSet<std::string>(R"({"open})");
    expectInvalidSet<std::string>(R"({"a" "b"})");
}

int main() {
    basic();
    operations();
    functional();
    serialization();
}
