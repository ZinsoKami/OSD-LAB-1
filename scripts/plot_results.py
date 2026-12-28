"""Графики ЛР-1. Без аргументов читаем results/results.csv относительно проекта."""
import argparse  # Параметры запуска
import csv  # Чтение таблицы результатов
import math  # Проверка времени и расчёт высоты
from pathlib import Path  # Пути к файлам

import matplotlib  # Выбор режима отрисовки
matplotlib.use("Agg")  # Сохранение PNG работает и без графической среды WSL.
import matplotlib.pyplot as plt  # Построение и сохранение графиков
from matplotlib.ticker import FuncFormatter, MaxNLocator  # Формат и число делений осей

ROOT = Path(__file__).resolve().parents[1]
COLORS = ["#086B72", "#CF551F", "#5D49AD", "#956209"]
MARKERS = ["o", "s", "^", "D"]


def read_results(path):
    data = {}
    with path.open(encoding="utf-8-sig", newline="") as file:
        for row in csv.DictReader(file):
            key = row["container"], row["operation"], row["scenario"]
            n = int(row["size"])
            count = int(row["operations"])
            ms = float(row["time_ms"])
            height = int(row["height"]) if row["height"] else None
            if n <= 0 or count <= 0 or not math.isfinite(ms) or ms <= 0:
                raise ValueError(f"{key}, n={n}: для логарифмической шкалы нужны положительные значения")
            if n in data.setdefault(key, {}):
                raise ValueError(f"Повтор измерения {key}, n={n}")
            data[key][n] = (ms, count, height)
    if not data:
        raise ValueError("CSV не содержит результатов")
    return data


def number(x, _=None):
    return f"{x:,.8g}".replace(",", " ").replace(".", ",")


def size_label(n):
    if n >= 1_000_000:
        return number(n / 1_000_000) + " млн"
    if n >= 1000:
        return number(n / 1000) + " тыс."
    return number(n)


def draw(folder, stem, title, note, sizes, series, unit="мс"):
    fig, ax = plt.subplots(figsize=(12, 6.8))
    fig.subplots_adjust(left=.105, right=.95, bottom=.18, top=.72)
    fig.text(.055, .92, title, fontsize=21, weight="bold", color="#163447")
    fig.text(.055, .86, note, fontsize=12, color="#425C69")
    ax.set_xscale("log")
    if unit == "мс":
        ax.set_yscale("log")
    else:
        ax.yaxis.set_major_locator(MaxNLocator(nbins=8, integer=True))
        if unit == "Уровни":
            ax.set_yticks(sorted({h for line in series.values() for h in line}))
    for i, (label, values) in enumerate(series.items()):
        ax.plot(sizes, values, label=label, color=COLORS[i], marker=MARKERS[i],
                linewidth=2.2, markersize=7, markeredgecolor="white", markeredgewidth=.8)
    ax.legend(loc="lower left", bbox_to_anchor=(-.01, 1.015), ncol=len(series),
              frameon=False, fontsize=11, borderaxespad=0)
    ax.set_xticks(sizes, [size_label(n) for n in sizes], fontsize=10)
    if unit == "мс" and not any(ax.get_ylim()[0] <= t <= ax.get_ylim()[1] for t in ax.get_yticks()):
        ax.set_yticks(sorted({v for line in series.values() for v in line}))
    ax.minorticks_off()
    ax.yaxis.set_major_formatter(FuncFormatter(number))
    ax.set_ylabel(unit, fontsize=12, labelpad=10)
    ax.set_xlabel("Число элементов в каждом множестве" if stem.startswith("set")
                  else "Число узлов дерева", fontsize=11, labelpad=11)
    ax.grid(color="#DDE5E9", linewidth=.8)
    ax.set_axisbelow(True)
    ax.spines[:].set_visible(False)
    ax.tick_params(length=0, pad=8, colors="#344F5E")
    axes = "Обе шкалы логарифмические" if unit == "мс" else "Логарифмическая шкала по горизонтали"
    fig.text(.055, .03, axes, color="#516B78", fontsize=10)
    fig.text(.95, .03, "ЛР-1   /   " + stem, ha="right", color="#516B78", fontsize=10)
    fig.savefig(folder / f"{stem}.png", dpi=160)
    plt.close(fig)


def plot_tree(data, folder, sizes):
    def values(op, scenario, metric="time"):
        result = []
        for n in sizes:
            ms, count, height = data["AVLTree", op, scenario][n]
            if metric == "height":
                if height is None or height <= 0:
                    raise ValueError(f"Не указана высота для n={n}")
                result.append(height)
            elif metric == "ns":
                result.append(ms * 1_000_000 / count)
            else:
                result.append(ms)
        return result

    orders = {"По возрастанию": "Ascending", "По убыванию": "Descending", "Случайно": "Random"}
    draw(folder, "tree_build", "Построение AVL-дерева",
         "Медиана времени вставки всех ключей при трёх порядках добавления.", sizes,
         {name: values("Build", order) for name, order in orders.items()})

    heights = {name: values("Build", order, "height") for name, order in orders.items()}
    heights["Минимум"] = [math.ceil(math.log2(n + 1)) for n in sizes]
    # Совпадающие кривые объединяем, чтобы ни одна не скрывала другую.
    groups = {}
    for name, line in heights.items():
        groups.setdefault(tuple(line), []).append(name)
    draw(folder, "tree_height", "Высота AVL-дерева",
         "Минимальная высота равна ⌈log₂(n + 1)⌉. Совпадающие ряды показаны одной линией.", sizes,
         {" / ".join(names): line for line, names in groups.items()}, "Уровни")

    draw(folder, "tree_queries", "Поиск, вставка и удаление",
         "Медиана времени серии разделена на число запросов. Размер дерева указан до начала серии.",
         sizes, {"Успешный поиск": values("Search", "Found", "ns"),
                 "Неуспешный поиск": values("Search", "Missing", "ns"),
                 "Вставка": values("Insert", "Random", "ns"),
                 "Удаление": values("Remove", "Random", "ns")}, "нс на операцию")
    draw(folder, "tree_linear", "Обход, копирование и свёртка",
         "Медиана времени одного вызова для всего дерева.", sizes,
         {"Обход ЛКП": values("Traverse", "LNR"), "Глубокая копия": values("Copy", "Deep"),
          "Сумма ключей": values("Reduce", "Sum")})
    draw(folder, "tree_transform", "Преобразование и отбор",
         "Время включает построение результата. Map делит ключи на два, Where оставляет кратные четырём.",
         sizes, {"Map · деление на два": values("Map", "DivideByTwo"),
                 "Where · кратные четырём": values("Where", "MultipleOfFour")})


def plot_sets(data, folder, sizes):
    operations = {"Union": "Объединение множеств", "Intersection": "Пересечение множеств",
                  "Difference": "Разность множеств A и B", "Subset": "Проверка включения A в B",
                  "Equality": "Проверка равенства множеств"}
    for op, title in operations.items():
        lines = {}
        for label, scenario in [("0 %", "Disjoint"), ("50 %", "Half"), ("100 %", "Identical")]:
            lines[label] = [data["Set", op, scenario][n][0] for n in sizes]
        draw(folder, "set_" + op.lower(), title,
             "Медиана времени одного вызова. Цвет показывает долю общих элементов в A и B.",
             sizes, lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, default=ROOT / "results/results.csv")
    parser.add_argument("--output", type=Path, default=ROOT / "results/graphs")
    args = parser.parse_args()
    try:
        data = read_results(args.input)
        if any(key[0] not in ("AVLTree", "Set") for key in data):
            raise ValueError("Неизвестный контейнер")
        args.output.mkdir(parents=True, exist_ok=True)
        for container, plot in [("AVLTree", plot_tree), ("Set", plot_sets)]:
            sizes = sorted({n for key, rows in data.items() if key[0] == container for n in rows})
            if sizes:
                plot(data, args.output, sizes)
                print(f"{container}: 5 графиков, размеров выборки: {len(sizes)}")
        print(args.output)
    except (OSError, KeyError, ValueError) as error:
        parser.error(f"Проверьте CSV и путь сохранения: {error}")


if __name__ == "__main__":
    main()
