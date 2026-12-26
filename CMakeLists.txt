cmake_minimum_required(VERSION 3.16)
project(Lab1 LANGUAGES CXX)

add_library(student src/Student.cpp)
target_include_directories(student PUBLIC include)
target_compile_features(student PUBLIC cxx_std_17)

add_library(data_generator src/DataGenerator.cpp)
target_include_directories(data_generator PUBLIC include)
target_compile_features(data_generator PUBLIC cxx_std_17)
target_link_libraries(data_generator PUBLIC student)

add_library(console_input src/cli/ConsoleInput.cpp)
target_include_directories(console_input PUBLIC include)
target_compile_features(console_input PUBLIC cxx_std_17)

add_library(console_output src/cli/ConsoleOutput.cpp)
target_include_directories(console_output PUBLIC include)
target_compile_features(console_output PUBLIC cxx_std_17)

add_library(type_actions src/cli/TypeActions.cpp)
target_link_libraries(type_actions PUBLIC console_input console_output data_generator)

add_library(benchmark
    src/benchmark/Benchmark.cpp
    src/benchmark/CsvWriter.cpp
    src/benchmark/BenchmarkData.cpp
    src/benchmark/TreeBenchmark.cpp
    src/benchmark/SetBenchmark.cpp
)
target_include_directories(benchmark PUBLIC include)
target_compile_features(benchmark PUBLIC cxx_std_17)

add_library(application src/cli/Application.cpp src/cli/BenchmarkMenu.cpp)
target_link_libraries(application PUBLIC type_actions benchmark)

add_executable(lab1 src/main.cpp)
target_link_libraries(lab1 PRIVATE application)

add_executable(tree_demo examples/TreeDemo.cpp)
target_include_directories(tree_demo PRIVATE include)
target_compile_features(tree_demo PRIVATE cxx_std_17)

include(CTest)
if(BUILD_TESTING)
    add_executable(avl_tests tests/AVLTreeTests.cpp)
    target_include_directories(avl_tests PRIVATE include)
    target_compile_features(avl_tests PRIVATE cxx_std_17)
    foreach(group basic rotations removal ownership random printer traversal operations subtrees serialization)
        add_test(NAME avl.${group} COMMAND avl_tests ${group})
    endforeach()

    add_executable(set_tests tests/SetTests.cpp)
    target_include_directories(set_tests PRIVATE include)
    target_compile_features(set_tests PRIVATE cxx_std_17)
    add_test(NAME set.basic_and_operations COMMAND set_tests)

    add_executable(student_tests tests/StudentTests.cpp)
    target_link_libraries(student_tests PRIVATE student)
    add_test(NAME student.basic COMMAND student_tests)

    add_executable(generator_tests tests/DataGeneratorTests.cpp)
    target_link_libraries(generator_tests PRIVATE data_generator)
    add_test(NAME generator.data COMMAND generator_tests)
    add_executable(input_tests tests/ConsoleInputTests.cpp)
    target_link_libraries(input_tests PRIVATE console_input)
    add_test(NAME cli.input COMMAND input_tests)
    add_executable(output_tests tests/ConsoleOutputTests.cpp)
    target_link_libraries(output_tests PRIVATE console_output)
    add_test(NAME cli.output COMMAND output_tests)

    add_executable(application_tests tests/ApplicationTests.cpp)
    target_link_libraries(application_tests PRIVATE application)
    add_test(NAME cli.navigation COMMAND application_tests)
    add_executable(type_actions_tests tests/TypeActionsTests.cpp)
    target_link_libraries(type_actions_tests PRIVATE type_actions)
    add_test(NAME cli.types COMMAND type_actions_tests)

    add_executable(benchmark_tests tests/BenchmarkTests.cpp)
    target_link_libraries(benchmark_tests PRIVATE benchmark)
    add_test(NAME benchmark.basic COMMAND benchmark_tests)
    add_executable(csv_tests tests/CsvWriterTests.cpp)
    target_link_libraries(csv_tests PRIVATE benchmark)
    add_test(NAME benchmark.csv COMMAND csv_tests)
    add_executable(benchmark_data_tests tests/BenchmarkDataTests.cpp)
    target_link_libraries(benchmark_data_tests PRIVATE benchmark)
    add_test(NAME benchmark.data COMMAND benchmark_data_tests)
    add_executable(tree_benchmark_tests tests/TreeBenchmarkTests.cpp)
    target_link_libraries(tree_benchmark_tests PRIVATE benchmark)
    add_test(NAME benchmark.tree COMMAND tree_benchmark_tests)
    add_executable(set_benchmark_tests tests/SetBenchmarkTests.cpp)
    target_link_libraries(set_benchmark_tests PRIVATE benchmark)
    add_test(NAME benchmark.set COMMAND set_benchmark_tests)
endif()
