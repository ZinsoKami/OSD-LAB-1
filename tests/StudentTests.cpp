#include "TreePrinter.hpp"
#include <sstream>       // Ввод и вывод через строки
#include "Student.hpp"
#include "Set.hpp"
#include <stdexcept>     // Сигнал об ошибке теста
#include <vector>        // Хранение последовательности значений

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

void dates() {
    Student valid(1, "Орлова", "Анна", "", "29.02.2000");
    CHECK(valid.getFullName() == "Орлова Анна");
    CHECK(valid.getBirthDate() == "29.02.2000");
    for (auto date : {"", "1.01.2000", "01-01-2000", "0a.01.2000", "29.02.1900",
                      "29.02.2001", "31.04.2000", "00.01.2000", "01.13.2000", "01.01.0000"}) {
        try {
            Student invalid(1, "Орлова", "Анна", "", date);
        } catch (const std::invalid_argument&) {
            continue;
        }
        CHECK(false);
    }
}

void ordering() {
    Student a(9, "Иванов", "Иван", "Иванович", "01.01.2005");
    Student b(10, "Иванов", "Иван", "Иванович", "02.02.2005");
    Student c(3, "Иванов", "Иван", "Петрович", "03.03.2005");
    Student d(2, "Иванов", "Пётр", "Андреевич", "04.04.2005");
    Student e(1, "Петров", "Алексей", "Иванович", "05.05.2005");
    Student same(9, "Иванов", "Иван", "Иванович", "06.06.2005");
    CHECK(a.getFullName() == "Иванов Иван Иванович");
    CHECK(a == same && !(same < a) && !(a < same));
    CHECK(a < b && b < c && c < d && d < e);

    AVLTree<Student> tree;
    Set<Student> group;
    for (const auto& s : {d, b, e, c, a}) {
        CHECK(tree.insert(s));
        CHECK(group.add(s));
    }
    CHECK(!tree.insert(same) && !group.add(same));
    std::vector<unsigned int> ids;
    tree.traverse("ЛКП", [&](const Student& s) { ids.push_back(s.getId()); });
    CHECK(ids == std::vector<unsigned int>({9, 10, 3, 2, 1}));
    CHECK(group.remove(a) && group.contains(b));
}

void streams() {
    Student a(101, "Иванов", "Иван", "Иванович", "15.03.2005");
    Student b(102, "Орлова", "Анна", "", "29.02.2004");
    std::ostringstream out;
    out << a << ' ' << b;
    CHECK(out.str() == "101;Иванов;Иван;Иванович;15.03.2005 102;Орлова;Анна;;29.02.2004");

    Student x, y;
    std::istringstream in(out.str());
    CHECK(in >> x >> y);
    CHECK(x == a && x.getBirthDate() == a.getBirthDate());
    CHECK(y == b && y.getBirthDate() == b.getBirthDate());

    for (auto text : {"-1;A;B;;01.01.2000", "1a;A;B;;01.01.2000",
                      "99999999999999999999;A;B;;01.01.2000", "1;A;B",
                      "1;A;B;;31.02.2000", "1;A;B;;01.01.2000;extra",
                      "1;;B;;01.01.2000", "1;A,B;C;;01.01.2000"}) {
        std::istringstream bad(text);
        CHECK(!(bad >> x));
        CHECK(x == a && x.getBirthDate() == a.getBirthDate());
    }

    AVLTree<Student> tree;
    tree.insert(a);
    tree.insert(b);
    CHECK(AVLTree<Student>::fromString(tree.toString()).toString() == tree.toString());
    std::ostringstream printed;
    printTree(tree, printed);
    CHECK(printed.str().find("101;Иванов") != std::string::npos);

    Set<Student> group;
    group.add(a);
    group.add(b);
    CHECK(Set<Student>::fromString(group.toString()).toString() == group.toString());
}

int main() {
    dates();
    ordering();
    streams();
}
