#pragma once

#include "cli/ConsoleInput.hpp"
#include "cli/ConsoleOutput.hpp"
#include "DataGenerator.hpp"

template<typename T>
struct Range {
    T min;
    T max;
};

template<typename T>
struct TypeActions;

template<>
struct TypeActions<int> {
    static int readValue(ConsoleInput& input, ConsoleOutput& screen);
    static Range<int> readRange(ConsoleInput& input, ConsoleOutput& screen);
    static int generate(DataGenerator& generator, Range<int> range);
};

template<>
struct TypeActions<double> {
    static double readValue(ConsoleInput& input, ConsoleOutput& screen);
    static Range<double> readRange(ConsoleInput& input, ConsoleOutput& screen);
    static double generate(DataGenerator& generator, Range<double> range);
};

template<>
struct TypeActions<std::string> {
    static std::string readValue(ConsoleInput& input, ConsoleOutput& screen);
    static Range<int> readRange(ConsoleInput& input, ConsoleOutput& screen);
    static std::string generate(DataGenerator& generator, Range<int> range);
};

template<>
struct TypeActions<Student> {
    static Student readValue(ConsoleInput& input, ConsoleOutput& screen);
    static Range<unsigned int> readRange(ConsoleInput& input, ConsoleOutput& screen);
    static Student generate(DataGenerator& generator, Range<unsigned int> range);
};
