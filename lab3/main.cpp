#include "sorts.hpp"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

std::vector<int> generate_sorted_array(std::size_t size) {
    std::vector<int> values(size);
    for (std::size_t i = 0; i < size; ++i) {
        values[i] = static_cast<int>(i + 1);
    }
    return values;
}

std::vector<int> generate_reverse_array(std::size_t size) {
    std::vector<int> values(size);
    for (std::size_t i = 0; i < size; ++i) {
        values[i] = static_cast<int>(size - i);
    }
    return values;
}

std::vector<int> generate_random_array(std::size_t size, std::mt19937& engine) {
    std::vector<int> values = generate_sorted_array(size);
    for (std::size_t remaining = size; remaining > 1; --remaining) {
        std::uniform_int_distribution<std::size_t> distribution(0, remaining - 1);
        std::size_t index = distribution(engine);
        std::swap(values[index], values[remaining - 1]);
    }
    return values;
}

void print_array(const std::vector<int>& values) {
    std::cout << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << values[i];
    }
    std::cout << "]\n";
}

void show_sort(const char* name, SortFunction sort, std::vector<int> values) {
    stats result = sort(values);
    std::cout << name << ": ";
    print_array(values);
    std::cout << "Comparisons: " << result.comparison_count
              << ", copies: " << result.copy_count << "\n";
}

void run_demo(const char* input_type, const std::vector<int>& values) {
    std::cout << "\n=== " << input_type << " ===\n";
    std::cout << "Original: ";
    print_array(values);
    show_sort("Selection sort", selection_sort, values);
    show_sort("Shell sort", shell_sort, values);
    show_sort("Natural merge sort", natural_merge_sort, values);
}

struct Experiment {
    const char* name;
    SortFunction sort;
    stats total;
};

void run_experiment(std::size_t size, std::mt19937& engine, std::ostream& csv) {
    const std::size_t trials = 100;
    Experiment experiments[] = {
        {"Selection sort", selection_sort, {}},
        {"Shell sort", shell_sort, {}},
        {"Natural merge sort", natural_merge_sort, {}}
    };

    for (std::size_t i = 0; i < trials; ++i) {
        const auto original = generate_random_array(size, engine);
        for (auto& experiment : experiments) {
            auto values = original;
            stats result = experiment.sort(values);
            experiment.total.comparison_count += result.comparison_count;
            experiment.total.copy_count += result.copy_count;
        }
    }

    for (const auto& experiment : experiments) {
        auto sorted = generate_sorted_array(size);
        auto reverse = generate_reverse_array(size);
        stats ordered = experiment.sort(sorted);
        stats reversed = experiment.sort(reverse);
        double average_comparisons = static_cast<double>(experiment.total.comparison_count) / trials;
        double average_copies = static_cast<double>(experiment.total.copy_count) / trials;

        std::cout << experiment.name << "\n";
        std::cout << "Random:  " << average_comparisons << ", " << average_copies << "\n";
        std::cout << "Sorted:  " << ordered.comparison_count << ", " << ordered.copy_count << "\n";
        std::cout << "Reverse: " << reversed.comparison_count << ", " << reversed.copy_count << "\n";

        csv << size << ',' << experiment.name << ",Random,"
            << average_comparisons << ',' << average_copies << '\n';
        csv << size << ',' << experiment.name << ",Sorted,"
            << ordered.comparison_count << ',' << ordered.copy_count << '\n';
        csv << size << ',' << experiment.name << ",Reverse,"
            << reversed.comparison_count << ',' << reversed.copy_count << '\n';
    }
}

bool run_experiments(std::mt19937& engine) {
    const std::size_t sizes[] = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000};
    std::error_code error;
    std::filesystem::create_directories("build", error);
    if (error) {
        std::cerr << "Cannot create build directory: " << error.message() << '\n';
        return false;
    }

    const char* path = "build/lab3_experiments.csv";
    const char* temporary_path = "build/lab3_experiments.csv.tmp";
    std::ofstream csv(temporary_path);
    if (!csv) {
        std::cerr << "Cannot open " << temporary_path << " for writing.\n";
        return false;
    }
    csv << "size,algorithm,input_type,comparison_count,copy_count\n";
    csv << std::fixed << std::setprecision(2);
    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t size : sizes) {
        std::cout << "\n=== Size " << size << " (comparisons, copies) ===\n" << std::flush;
        run_experiment(size, engine, csv);
    }
    csv.close();
    if (!csv) {
        std::cerr << "Cannot write results to " << temporary_path << '\n';
        return false;
    }
    std::filesystem::rename(temporary_path, path, error);
    if (error) {
        std::cerr << "Cannot save results: " << error.message() << '\n';
        return false;
    }
    std::cout << "Results saved to " << path << '\n';
    return true;
}

int main(int argc, char* argv[]) {
    std::mt19937 engine(42);
    if (argc == 2 && std::string_view(argv[1]) == "--experiments") {
        return run_experiments(engine) ? 0 : 1;
    }
    if (argc != 1) {
        std::cout << "Usage: lab3 [--experiments]\n";
        return 1;
    }

    const std::size_t size = 10;
    run_demo("Random", generate_random_array(size, engine));
    run_demo("Sorted", generate_sorted_array(size));
    run_demo("Reverse", generate_reverse_array(size));
}
