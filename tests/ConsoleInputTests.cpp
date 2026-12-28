#include "cli/ConsoleInput.hpp"
#include <limits>        // Границы числовых типов
#include <sstream>       // Ввод и вывод через строки
#include <stdexcept>     // Сигнал об ошибке теста

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

int main() {
    std::istringstream lines(
        "\nabc\n123abc\n12.5\n10 20\n99999999999999999\n  -7  \n"
        "  -1\n4294967296\n4294967295\n"
        "nan\ninf\n1e500\n3,5\n1.25e1\n"
        "-1\n4\n2\nда нет\n Да \nn\n"
        "Иван Иванов\r\n\n\n0");
    std::ostringstream output;
    ConsoleInput input(lines, output);
    CHECK(input.readInt("> ") == -7);
    CHECK(output.str().find("Введите одно целое число.") != std::string::npos);
    CHECK(input.readUnsigned("") == std::numeric_limits<unsigned int>::max());
    CHECK(input.readDouble("") == 12.5);
    CHECK(input.readChoice("", 0, 3) == 2);
    CHECK(input.readYesNo(""));
    CHECK(!input.readYesNo(""));
    CHECK(input.readString("") == "Иван Иванов");
    CHECK(input.readString("").empty());
    input.waitForEnter();
    CHECK(input.readUnsigned("") == 0);

    try {
        input.readChoice("", 3, 0);
        CHECK(false);
    } catch (const std::invalid_argument&) {}

    try {
        input.readString("");
        CHECK(false);
    } catch (const ConsoleInput::EndOfInput&) {}

    std::istringstream truncated("bad\n");
    ConsoleInput retry(truncated, output);
    try {
        retry.readInt("");
        CHECK(false);
    } catch (const ConsoleInput::EndOfInput&) {}
}
