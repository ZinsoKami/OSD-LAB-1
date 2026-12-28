#include "DataGenerator.hpp"

#include <cmath>         // Соседнее представимое число
#include <limits>        // Границы числовых типов
#include <stdexcept>     // Сигнал об ошибке теста

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

template<typename Function>
void expectInvalid(Function generate) {
    try {
        generate();
    } catch (const std::invalid_argument&) {
        return;
    }
    CHECK(false);
}

void numbers() {
    DataGenerator a(42), b(42);
    int first = a.generateInt(-20, 20);
    double second = a.generateDouble(-0.5, 1.5);
    a.setSeed(42);
    CHECK(a.generateInt(-20, 20) == first);
    CHECK(a.generateDouble(-0.5, 1.5) == second);

    a.setSeed(42);
    CHECK(a.generateInt(7, 7) == 7);
    CHECK(a.generateDouble(-2.5, -2.5) == -2.5);
    for (int i = 0; i < 1000; ++i) {
        int x = a.generateInt(-20, 20);
        double y = a.generateDouble(-0.5, 1.5);
        CHECK(x >= -20 && x <= 20);
        CHECK(y >= -0.5 && y < 1.5);
        CHECK(x == b.generateInt(-20, 20));
        CHECK(y == b.generateDouble(-0.5, 1.5));
    }

    double upper = std::nextafter(1.0, 2.0);
    for (int i = 0; i < 20; ++i) CHECK(a.generateDouble(1.0, upper) == 1.0);

    const double limit = std::numeric_limits<double>::max();
    expectInvalid([&] { a.generateInt(5, 2); });
    expectInvalid([&] { a.generateDouble(1, -1); });
    expectInvalid([&] { a.generateDouble(NAN, 1); });
    expectInvalid([&] { a.generateDouble(0, INFINITY); });
    expectInvalid([&] { a.generateDouble(-limit, limit); });
}

void stringsAndStudents() {
    DataGenerator generator(42);
    CHECK(generator.generateString(0, 0).empty());
    CHECK(generator.generateString(1, 1).size() == 1);
    expectInvalid([&] { generator.generateString(-1, 5); });
    expectInvalid([&] { generator.generateString(5, 2); });
    expectInvalid([&] { generator.generateStudent(2, 1); });

    const auto limit = std::numeric_limits<unsigned int>::max();
    CHECK(generator.generateStudent(limit, limit).getId() == limit);

    generator.setSeed(17);
    DataGenerator reference(17);
    for (int i = 0; i < 1000; ++i) {
        auto word = generator.generateString(2, 10);
        CHECK(word == reference.generateString(2, 10));
        CHECK(word.size() >= 2 && word.size() <= 10);
        CHECK(word[0] >= 'A' && word[0] <= 'Z');
        for (std::size_t j = 1; j < word.size(); ++j) {
            CHECK(word[j] >= 'a' && word[j] <= 'z');
        }

        auto student = generator.generateStudent(100, 150);
        auto other = reference.generateStudent(100, 150);
        CHECK(student.getId() >= 100 && student.getId() <= 150);
        CHECK(student == other && student.getBirthDate() == other.getBirthDate());
        int year = std::stoi(student.getBirthDate().substr(6));
        CHECK(year >= 2000 && year <= 2007);
    }
}

int main() {
    numbers();
    stringsAndStudents();
}
