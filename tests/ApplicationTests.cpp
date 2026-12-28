#include "cli/Application.hpp"

#include <sstream>       // Ввод и вывод через строки
#include <stdexcept>     // Сигнал об ошибке теста
#include <string>        // Хранение и обработка строк

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

std::string runMenu(const std::string& commands) {
    std::istringstream in(commands);
    std::ostringstream out;
    Application app(in, out);
    app.run();
    return out.str();
}

void collections() {
    auto tree = runMenu("1\n1\n2\n1\n4\n4\n2\n6\n4\n\n6\n\n7\n3\n\n"
                        "9\n2\n2\n\n10\n\n1\n11\n1\n\n5\n2\n\n4\n2\n\n0\ny\n0\n0\n");
    CHECK(tree.find("уникальных: 3, дубликатов: 1") != std::string::npos);
    CHECK(tree.find("4 [h=2]") != std::string::npos);
    CHECK(tree.find("2 4 6 ") != std::string::npos);
    CHECK(tree.find("B входит в A: да") != std::string::npos);
    CHECK(tree.find("2 # #") != std::string::npos);
    CHECK(tree.find("Элемент найден.") != std::string::npos);
    CHECK(tree.find("Элемент удалён.") != std::string::npos);

    auto sets = runMenu("2\n1\n2\n3\n{1,2,3}\n\n1\n2\n3\n{2,3,4}\n\n"
                        "7\n2\n0\n\n9\n2\n{7,}\n\n9\n1\n\n8\n8\n\n"
                        "10\nнет\n\n0\ny\n0\n0\n");
    CHECK(sets.find("Результат:\n{2, 3}") != std::string::npos);
    CHECK(sets.find("Некорректные данные.") != std::string::npos);
    CHECK(sets.find("Сумма: 9") != std::string::npos);

    auto numbers = runMenu("1\n2\n2\n2\n5\n2.5\n2.5\n42\n\n8\n3\n0\n\n");
    CHECK(numbers.find("6.25 [h=1]") != std::string::npos);
    auto strings = runMenu("2\n3\n3\nдва слова\n\n8\n1\nэто \n0\n\n");
    CHECK(strings.find("это два слова") != std::string::npos);
    auto students = runMenu("2\n4\n2\n2\n1\n17\n17\n42\n\n8\n6\n\n");
    CHECK(students.find("ID: 17") != std::string::npos);
    auto overflow = runMenu("1\n1\n3\n50000\n\n8\n3\n\n11\n1\n\n");
    CHECK(overflow.find("Результат выходит") != std::string::npos);
    CHECK(overflow.find("50000 # #") != std::string::npos);
}

int main() {
    collections();
    auto config = runMenu("3\n4\n1\n0\n12500\n2\n-1\n3\n3\n17\n0\n0\n3\n4\n4\n0\n0\n0\n");
    CHECK(config.find("Размеры: 10000 12500\nПовторов: 3    Seed: 17") != std::string::npos);
    CHECK(config.rfind("Повторов: 5    Seed: 42") > config.rfind("Seed: 17"));
    CHECK(runMenu("3\n4\n1\n").find("Работа завершена.") != std::string::npos);
    auto output = runMenu("abc\n9\n1\n1\n0\n0\n2\n4\n0\n0\n3\n0\n0\n");
    CHECK(output.find("AVL-дерево | int") != std::string::npos);
    CHECK(output.find("Множество | Student") != std::string::npos);
    CHECK(output.find("Полное исследование") != std::string::npos);
    CHECK(output.find("Работа завершена.") != std::string::npos);
    CHECK(runMenu("0\n1\n").find("Тип элементов") == std::string::npos);
    CHECK(runMenu("1\n").find("Работа завершена.") != std::string::npos);
}
