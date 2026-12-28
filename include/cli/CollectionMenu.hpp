#pragma once
#include "Set.hpp"
#include "TreePrinter.hpp"
#include "cli/TypeActions.hpp"
#include <cmath>         // Вычисление модуля числа
#include <iostream>      // Вывод меню и результатов
#include <limits>        // Границы числовых типов
#include <type_traits>   // Выбор обработки по типу

// Общие команды двух меню. Коллекции живут до выхода из выбранного типа.
template <class T, class Collection> class CollectionMenu {
    ConsoleInput& input;
    ConsoleOutput& screen;
    std::ostream& out;
    Collection items[2];
    int active = 0;
    static constexpr bool tree = std::is_same_v<Collection, AVLTree<T>>;

    bool insert(Collection& target, const T& value) {
        if constexpr (tree)
            return target.insert(value);
        else
            return target.add(value);
    }

    void replace(int index, Collection result) {
        if (!items[index].isEmpty() && !input.readYesNo("Заменить содержимое коллекции?")) return;
        items[index] = std::move(result);
        screen.success("Данные сохранены.");
    }

    void load() {
        auto text = input.readString("Введите запись > ");
        replace(active, Collection::fromString(text));
    }

    void fill() {
        screen.option(1, "Ручной ввод");
        screen.option(2, "Автоматическая генерация");
        screen.option(3, "Восстановить из строки");
        screen.option(0, "Назад");
        int mode = input.readChoice("Способ заполнения > ", 0, 3);
        if (!mode) return;
        if (mode == 3) return load();
        unsigned count = input.readUnsigned("Количество значений > ");
        Collection result;
        if (mode == 1) {
            for (unsigned i = 0; i < count; ++i) {
                out << "Элемент " << i + 1 << " из " << count << '\n';
                insert(result, TypeActions<T>::readValue(input, screen));
            }
        } else {
            auto range = TypeActions<T>::readRange(input, screen);
            DataGenerator generator(input.readUnsigned("Seed > "));
            for (unsigned i = 0; i < count; ++i)
                insert(result, TypeActions<T>::generate(generator, range));
        }
        out << "Всего: " << count << ", уникальных: " << result.getSize()
            << ", дубликатов: " << count - result.getSize() << '\n';
        replace(active, std::move(result));
    }

    void show(const Collection& data) {
        if constexpr (tree)
            printTree(data, out);
        else
            out << data.toString() << '\n';
    }

    void common(int cmd) {
        auto& current = items[active];
        if (cmd == 2) return fill();
        if (cmd == 6) return show(current);
        auto value = TypeActions<T>::readValue(input, screen);
        if (cmd == 3)
            screen.success(insert(current, value) ? "Элемент добавлен."
                                                  : "Дубликат. Состав не изменился.");
        if (cmd == 4)
            screen.success(current.remove(value) ? "Элемент удалён." : "Элемент отсутствует.");
        if (cmd == 5)
            screen.success(current.contains(value) ? "Элемент найден." : "Элемент отсутствует.");
    }

    void functional();

public:
    CollectionMenu(ConsoleInput& in, ConsoleOutput& display)
        : input(in), screen(display), out(display.stream()) {}

    void save(Collection result) {
        out << "Результат:\n";
        show(result);
        int target = input.readChoice("Сохранить в 1 — A, 2 — B, 0 — не сохранять > ", 0, 2);
        if (target) replace(target - 1, std::move(result));
    }

    template <class Extra> void run(const std::string& title, Extra extra) {
        while (true) {
            screen.clear();
            screen.title(title);
            for (int i = 0; i < 2; ++i) {
                out << (i == active ? "* " : "  ") << (i ? "B" : "A")
                    << "   Размер: " << items[i].getSize();
                if constexpr (tree)
                    out << "   Высота: " << items[i].getHeight();
                else if (items[i].getSize() <= 15)
                    out << "   " << items[i].toString();
                out << '\n';
            }
            screen.separator();
            screen.option(1, "Сменить активную коллекцию (*)");
            screen.option(2, "Заполнить заново");
            screen.option(3, "Добавить элемент");
            screen.option(4, "Удалить элемент");
            screen.option(5, "Найти элемент");
            screen.option(6, tree ? "Показать дерево" : "Показать множество");
            screen.option(7, tree ? "Обход дерева" : "Операции над A и B");
            screen.option(8, "Map, Where, Reduce");
            if constexpr (tree) {
                screen.option(9, "Извлечь поддерево");
                screen.option(10, "Проверить вхождение другого дерева в активное");
            }
            constexpr int io = tree ? 11 : 9;
            screen.option(io, "Запись и чтение строки");
            screen.option(io + 1, "Очистить активную коллекцию");
            screen.option(0, "Назад");
            int cmd = input.readChoice("Ваш выбор > ", 0, io + 1);
            if (!cmd) {
                if ((items[0].isEmpty() && items[1].isEmpty()) ||
                    input.readYesNo("Выйти из раздела и удалить обе коллекции?"))
                    return;
                continue;
            }
            if (cmd == 1) {
                active = 1 - active;
                continue;
            }
            try {
                if (cmd <= 6)
                    common(cmd);
                else if (cmd == 8)
                    functional();
                else if (cmd == io) {
                    int action =
                        input.readChoice("1 — вывести строку, 2 — прочитать, 0 — назад > ", 0, 2);
                    if (action == 1) out << items[active].toString() << '\n';
                    if (action == 2) load();
                } else if (cmd == io + 1) {
                    if (input.readYesNo("Очистить активную коллекцию?")) items[active].clear();
                } else
                    extra(cmd, items, active);
            } catch (const std::invalid_argument& e) {
                screen.error(std::string("Некорректные данные. ") + e.what());
            } catch (const std::out_of_range& e) {
                screen.error(e.what());
            } catch (const std::overflow_error& e) {
                screen.error(e.what());
            }
            input.waitForEnter();
        }
    }
};

#include "cli/FunctionalMenu.tpp"
