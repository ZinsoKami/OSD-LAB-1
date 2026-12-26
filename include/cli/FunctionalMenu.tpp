template <class T, class Collection> void CollectionMenu<T, Collection>::functional() {
    const auto& data = items[active];
    if constexpr (std::is_arithmetic_v<T>) {
        screen.option(1, "Map — прибавить число");
        screen.option(2, "Map — умножить на число");
        screen.option(3, "Map — квадрат");
        screen.option(4, "Map — модуль");
        screen.option(5, "Where — больше порога");
        screen.option(6, "Where — меньше порога");
        screen.option(7, "Where — в диапазоне включительно");
        screen.option(8, "Reduce — сумма");
        screen.option(9, "Reduce — минимум");
        screen.option(10, "Reduce — максимум");
        if constexpr (std::is_same_v<T, int>) screen.option(11, "Where — чётные");
        int op = input.readChoice("Операция (0 — назад) > ", 0, std::is_same_v<T, int> ? 11 : 10);
        if (!op) return;
        if (op <= 4) {
            T arg = op <= 2 ? TypeActions<T>::readValue(input, screen) : 0;
            save(data.map([&](T x) {
                long double v = x;
                if (op == 1) v += arg;
                if (op == 2) v *= arg;
                if (op == 3) v *= v;
                if (op == 4) v = std::abs(v);
                if (v < std::numeric_limits<T>::lowest() || v > std::numeric_limits<T>::max())
                    throw std::overflow_error("Результат выходит за границы типа.");
                return static_cast<T>(v);
            }));
        } else if (op <= 6) {
            T limit = TypeActions<T>::readValue(input, screen);
            save(data.where([&](T x) { return op == 5 ? x > limit : x < limit; }));
        } else if (op == 7) {
            auto r = TypeActions<T>::readRange(input, screen);
            save(data.where([&](T x) { return r.min <= x && x <= r.max; }));
        } else if (op == 8) {
            auto sum = data.reduce([](T x, long double acc) { return acc + x; }, 0.0L);
            out << "Сумма: " << sum << '\n';
        } else if (op <= 10) {
            if (data.isEmpty()) return screen.error("Коллекция пуста.");
            T initial = op == 9 ? std::numeric_limits<T>::max() : std::numeric_limits<T>::lowest();
            auto result = data.reduce(
                [&](T x, T acc) { return op == 9 ? std::min(x, acc) : std::max(x, acc); }, initial);
            out << "Результат: " << result << '\n';
        } else if constexpr (std::is_same_v<T, int>) {
            save(data.where([](int x) { return x % 2 == 0; }));
        }
    } else if constexpr (std::is_same_v<T, std::string>) {
        screen.option(1, "Map — добавить префикс");
        screen.option(2, "Map — добавить суффикс");
        screen.option(3, "Where — содержит подстроку");
        screen.option(4, "Where — длина в байтах");
        screen.option(5, "Reduce — соединить строки");
        screen.option(6, "Reduce — суммарная длина в байтах");
        int op = input.readChoice("Операция (0 — назад) > ", 0, 6);
        if (!op) return;
        if (op <= 2) {
            auto part = input.readString("Текст > ");
            save(data.map([&](const T& x) { return op == 1 ? part + x : x + part; }));
        } else if (op == 3) {
            auto part = input.readString("Подстрока > ");
            save(data.where([&](const T& x) { return x.find(part) != T::npos; }));
        } else if (op == 4) {
            auto size = input.readUnsigned("Байт > ");
            save(data.where([&](const T& x) { return x.size() == size; }));
        } else if (op == 5) {
            auto joined = data.reduce(
                [](const T& x, T& acc) {
                    acc += x;
                    return std::move(acc);
                },
                T{});
            out << "Результат: " << joined << '\n';
        } else {
            out << "Байт: "
                << data.reduce([](const T& x, std::size_t n) { return n + x.size(); },
                               std::size_t{})
                << '\n';
        }
    } else {
        screen.option(1, "Map — сдвиг ID");
        screen.option(2, "Where — фамилия");
        screen.option(3, "Where — год рождения");
        screen.option(4, "Where — диапазон ID");
        screen.option(5, "Reduce — количество студентов с заданной фамилией");
        screen.option(6, "Reduce — минимальный ID");
        screen.option(7, "Reduce — максимальный ID");
        int op = input.readChoice("Операция (0 — назад) > ", 0, 7);
        if (!op) return;
        if (op == 1) {
            long long delta = input.readInt("Изменение ID > ");
            save(data.map([&](const T& x) {
                long long id = x.getId() + delta;
                if (id < 0 || id > std::numeric_limits<unsigned>::max())
                    throw std::overflow_error("Недопустимый ID.");
                return Student(static_cast<unsigned>(id), x.getLastName(), x.getFirstName(),
                               x.getMiddleName(), x.getBirthDate());
            }));
        } else if (op == 2 || op == 5) {
            auto name = input.readString("Фамилия > ");
            if (op == 2)
                save(data.where([&](const T& x) { return x.getLastName() == name; }));
            else
                out << "Количество: "
                    << data.reduce(
                           [&](const T& x, std::size_t n) { return n + (x.getLastName() == name); },
                           std::size_t{})
                    << '\n';
        } else if (op == 3) {
            int year = input.readChoice("Год > ", 1, 9999);
            save(data.where(
                [&](const T& x) { return std::stoi(x.getBirthDate().substr(6)) == year; }));
        } else if (op == 4) {
            auto r = TypeActions<T>::readRange(input, screen);
            save(data.where([&](const T& x) { return r.min <= x.getId() && x.getId() <= r.max; }));
        } else {
            if (data.isEmpty()) return screen.error("Коллекция пуста.");
            unsigned initial = op == 6 ? std::numeric_limits<unsigned>::max() : 0;
            out << "ID: "
                << data.reduce(
                       [&](const T& x, unsigned n) {
                           return op == 6 ? std::min(n, x.getId()) : std::max(n, x.getId());
                       },
                       initial)
                << '\n';
        }
    }
}
