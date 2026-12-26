#pragma once

#include "cli/BenchmarkMenu.hpp"
#include "cli/ConsoleInput.hpp"
#include "cli/ConsoleOutput.hpp"

class Application {
private:
    ConsoleInput input;
    ConsoleOutput screen;

    void mainMenu();
    void typeMenu(bool tree);
    BenchmarkMenu benchmarks{input, screen};

public:
    Application() = default;
    Application(std::istream& in, std::ostream& out);
    void run();
};
