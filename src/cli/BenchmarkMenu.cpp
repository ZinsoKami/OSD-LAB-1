#include "cli/BenchmarkMenu.hpp"
#include "benchmark/CsvWriter.hpp"
#include "benchmark/SetBenchmark.hpp"
#include "benchmark/TreeBenchmark.hpp"

#include <filesystem>    // Путь к файлу результатов
#include <ostream>       // Вывод в поток
#include <string>        // Хранение и обработка строк

BenchmarkMenu::BenchmarkMenu(ConsoleInput& input, ConsoleOutput& screen)
    : input(input), screen(screen) {}

std::vector<int> BenchmarkMenu::sizes() const {
    std::vector<int> result;
    for (int n : {10000, 25000, 50000, 100000, 250000, 500000, 1000000,
                  2500000, 5000000, 10000000, 25000000, 50000000}) {
        if (n < settings.maximum) result.push_back(n);
    }
    result.push_back(settings.maximum);
    return result;
}

void BenchmarkMenu::showSettings() const {
    auto& out = screen.stream();
    out << "Размеры:";
    for (int n : sizes()) out << ' ' << n;
    out << "\nПовторов: " << settings.repeats << "    Seed: " << settings.seed << '\n';
    screen.separator();
}

void BenchmarkMenu::configure() {
    while (true) {
        screen.clear();
        screen.title("Параметры исследования");
        showSettings();
        screen.option(1, "Максимальное число элементов");
        screen.option(2, "Количество повторов");
        screen.option(3, "Начальное значение генератора (seed)");
        screen.option(4, "Восстановить настройки по умолчанию");
        screen.option(0, "Назад");
        switch (input.readChoice("Ваш выбор > ", 0, 4)) {
            case 1:
                settings.maximum = input.readChoice("Максимум (1–100000000) > ", 1, 100000000);
                break;
            case 2:
                settings.repeats = input.readChoice("Повторов (1–100) > ", 1, 100);
                break;
            case 3: settings.seed = input.readUnsigned("Seed > "); break;
            case 4: settings = Settings{}; break;
            case 0: return;
        }
    }
}

void BenchmarkMenu::execute(int mode) {
    namespace fs = std::filesystem;
    const char* names[] = {"tree.csv", "set.csv", "results.csv"};
    const auto path = fs::absolute(fs::path("results") / names[mode - 1]);
    auto& out = screen.stream();
    out << "Файл: " << path.string() << '\n';
    if (fs::exists(path) && !input.readYesNo("Файл уже существует. Перезаписать?")) return;
    if (settings.maximum > 1000000 &&
        !input.readYesNo("Большие выборки могут потребовать несколько ГБ памяти. Продолжить?")) {
        return;
    }

    const auto points = sizes();
    std::vector<BenchmarkResult> rows;
    for (std::size_t i = 0; i < points.size(); ++i) {
        const int n = points[i];
        out << '[' << i + 1 << '/' << points.size() << "] n = " << n;
        if (mode != 2) {
            out << "   AVLTree..." << std::flush;
            auto batch = TreeBenchmark::run(n, settings.seed, settings.repeats);
            rows.insert(rows.end(), batch.begin(), batch.end());
        }
        if (mode != 1) {
            out << "   Set..." << std::flush;
            auto batch = SetBenchmark::run(n, settings.seed, settings.repeats);
            rows.insert(rows.end(), batch.begin(), batch.end());
        }
        out << "   готово\n";
    }
    CsvWriter::write(path, rows);
    screen.success("Сохранено результатов: " + std::to_string(rows.size()));
}

void BenchmarkMenu::run() {
    while (true) {
        screen.clear();
        screen.title("Исследование производительности");
        showSettings();
        screen.option(1, "Исследование AVL-дерева");
        screen.option(2, "Исследование множества");
        screen.option(3, "Полное исследование");
        screen.option(4, "Настройка параметров");
        screen.option(0, "Назад");
        int mode = input.readChoice("Ваш выбор > ", 0, 4);
        if (!mode) return;
        if (mode == 4) {
            configure();
            continue;
        }
        try {
            execute(mode);
        } catch (const ConsoleInput::EndOfInput&) {
            throw;
        } catch (const std::exception& e) {
            screen.error(std::string("Исследование не завершено. ") + e.what());
        }
        input.waitForEnter();
    }
}
