import csv
from pathlib import Path

from matplotlib.backends.backend_pdf import PdfPages
from matplotlib.figure import Figure


BUILD = Path(__file__).resolve().parent.parent / "build"
CSV_FILE = BUILD / "lab3_experiments.csv"
OUTPUT = BUILD / "plots"
SIZES = [1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000]
ALGORITHMS = [
    ("Selection sort", "#4549b6", "s", 6),
    ("Shell sort", "#bf500c", "o", 9),
    ("Natural merge sort", "#00796c", "D", 4),
]


def get_counts(rows, input_type, algorithm, column):
    """
    Собирает значения для одной линии графика.
    :param rows: Список строк CSV, каждая строка представлена словарём.
    :param input_type: Порядок элементов в массиве (Random, Sorted или Reverse).
    :param algorithm: Название сортировки из столбца algorithm.
    :param column: Столбец с числом сравнений (comparison_count) или копирований (copy_count).
    :return: Список значений в порядке размеров массива, заданном в SIZES.
    """
    counts = {}
    for row in rows:
        if row["input_type"] == input_type and row["algorithm"] == algorithm:
            size = int(row["size"])
            if size in counts:
                raise ValueError(f"Duplicate result for {input_type}, {algorithm}, {size}")
            counts[size] = float(row[column])
    return [counts[size] for size in SIZES]


def save_chart(pdf, rows, input_type, metric):
    """
    Строит один график для трёх сортировок, сохраняет его в PNG и добавляет страницу в PDF.
    :param pdf: Открытый документ PdfPages для всех графиков.
    :param rows: Список строк CSV с результатами экспериментов.
    :param input_type: Порядок элементов в массиве (Random, Sorted или Reverse).
    :param metric: Показатель для оси Y (Comparisons для сравнений, Copies для копирований).
    :return: None. Функция сохраняет график в файлы.
    """
    fig = Figure(figsize=(10, 6), layout="constrained")
    ax = fig.subplots()
    order = "reverse-sorted" if input_type == "Reverse" else input_type.lower()
    fig.suptitle(f"{metric} on {order} arrays", size=18, weight="bold")

    note = "Mean of 100 random permutations" if input_type == "Random" else "One run per array size"
    if input_type == "Sorted" and metric == "Copies":
        note += "   •   Selection and natural merge sort both make zero copies."
    else:
        ax.set_yscale("log")
    ax.set_title(note, size=11)

    column = "comparison_count" if metric == "Comparisons" else "copy_count"
    for name, color, marker, size in ALGORITHMS:
        counts = get_counts(rows, input_type, name, column)
        last = f"{counts[-1]:,.2f}" if input_type == "Random" else f"{counts[-1]:,.0f}"
        ax.plot(SIZES, counts, label=f"{name}\n{last}", color=color,
                marker=marker, markersize=size, markerfacecolor="white" if marker == "o" else color)

    ax.set_xscale("log")
    ax.set_xticks(SIZES, [size // 1000 for size in SIZES])
    ax.set_xlabel("Array size in thousands (log scale)")
    ax.set_ylabel(f"Operations ({ax.get_yscale()} scale)")
    ax.yaxis.set_major_formatter("{x:,.0f}")
    ax.minorticks_off()
    ax.grid(axis="y", color="#dce3eb")
    fig.legend(loc="outside lower center", title="At 50,000 elements", ncols=3, frameon=False)

    filename = f"{metric}_{input_type}.png".lower()
    fig.savefig(OUTPUT / filename, dpi=180)
    pdf.savefig(fig)


def main():
    """
    Читает CSV и для каждого типа массива строит отдельные графики сравнений и копирований.
    :return: None. В папке build/plots создаются шесть PNG-файлов и один общий PDF.
    """
    if not CSV_FILE.exists():
        raise SystemExit("Run ./build/lab3 --experiments first.")
    with CSV_FILE.open(newline="", encoding="utf-8") as file:
        rows = list(csv.DictReader(file))

    OUTPUT.mkdir(exist_ok=True)
    with PdfPages(OUTPUT / "sorting_results.pdf") as pdf:
        for input_type in ("Random", "Sorted", "Reverse"):
            save_chart(pdf, rows, input_type, "Comparisons")
            save_chart(pdf, rows, input_type, "Copies")
    print(f"Charts saved to {OUTPUT}")


if __name__ == "__main__":
    main()
