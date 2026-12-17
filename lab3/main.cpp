#include "sorts.hpp"
#include <cstddef>
#include <iostream>
#include <random>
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

int main() {
    const std::size_t size = 10;
    std::mt19937 engine(42);
    run_demo("Random", generate_random_array(size, engine));
    run_demo("Sorted", generate_sorted_array(size));
    run_demo("Reverse", generate_reverse_array(size));
}
