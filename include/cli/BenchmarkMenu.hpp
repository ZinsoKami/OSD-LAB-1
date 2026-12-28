#pragma once

#include "cli/ConsoleInput.hpp"
#include "cli/ConsoleOutput.hpp"
#include <vector>        // Размеры выборок

class BenchmarkMenu {
    struct Settings {
        int maximum = 1000000;
        int repeats = 5;
        unsigned seed = 42;
    };

    ConsoleInput& input;
    ConsoleOutput& screen;
    Settings settings;

    std::vector<int> sizes() const;
    void showSettings() const;
    void configure();
    void execute(int mode);

public:
    BenchmarkMenu(ConsoleInput& input, ConsoleOutput& screen);
    void run();
};
