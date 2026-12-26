#include "cli/Application.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

std::string runMenu(const std::string& commands) {
    std::istringstream in(commands);
    std::ostringstream out;
    Application app(in, out);
    app.run();
    return out.str();
}

int main() {
    auto output = runMenu("abc\n9\n1\n1\n\n0\n2\n4\n\n0\n3\n\n0\n");
    CHECK(output.find("AVL-дерево | int") != std::string::npos);
    CHECK(output.find("Множество | Student") != std::string::npos);
    CHECK(output.find("Замеры пока недоступны") != std::string::npos);
    CHECK(output.find("Работа завершена.") != std::string::npos);
    CHECK(runMenu("0\n1\n").find("Тип элементов") == std::string::npos);
    CHECK(runMenu("1\n").find("Работа завершена.") != std::string::npos);
}
