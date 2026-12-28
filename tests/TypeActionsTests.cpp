#include "cli/TypeActions.hpp"
#include <sstream>       // Ввод и вывод через строки
#include <stdexcept>     // Сигнал об ошибке теста

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

template<typename T>
void checkSeries(ConsoleInput& input, ConsoleOutput& screen, DataGenerator& generator,
                 const T& expected) {
    auto range = TypeActions<T>::readRange(input, screen);
    for (int i = 0; i < 3; ++i) {
        CHECK(TypeActions<T>::generate(generator, range) == expected);
    }
}

int main() {
    std::istringstream lines(
        "-4\n0.25\nИван Иванов\n"
        "-1\n17\n\nАнна\n\nОрлова\nАнна\n\n31.02.2004\n29.02.2004\n"
        "5\n2\n7\n7\n"
        "-1e308\n1e308\n1.5\n1.5\n"
        "-1\n2\n0\n0\n"
        "50\n40\n15\n15\n");
    std::ostringstream result;
    ConsoleInput input(lines, result);
    ConsoleOutput screen(result);
    CHECK(TypeActions<int>::readValue(input, screen) == -4);
    CHECK(TypeActions<double>::readValue(input, screen) == 0.25);
    CHECK(TypeActions<std::string>::readValue(input, screen) == "Иван Иванов");
    auto student = TypeActions<Student>::readValue(input, screen);
    CHECK(student.getFullName() == "Орлова Анна");
    CHECK(student.getId() == 17 && student.getBirthDate() == "29.02.2004");

    DataGenerator generator(42);
    checkSeries(input, screen, generator, 7);
    checkSeries(input, screen, generator, 1.5);
    checkSeries(input, screen, generator, std::string{});
    auto ids = TypeActions<Student>::readRange(input, screen);
    for (int i = 0; i < 3; ++i) {
        CHECK(TypeActions<Student>::generate(generator, ids).getId() == 15);
    }
}
