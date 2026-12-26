#pragma once

#include "cli/ConsoleInput.hpp"
#include "cli/ConsoleOutput.hpp"

class Application {
private:
    ConsoleInput input;
    ConsoleOutput screen;

    void mainMenu();
    void typeMenu(std::string_view title);
    void benchmarkMenu();

public:
    Application() = default;
    Application(std::istream& in, std::ostream& out);
    void run();
};
