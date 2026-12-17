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

int main() {
    const std::size_t size = 10;
    std::mt19937 engine(42);

    std::cout << "Random: ";
    print_array(generate_random_array(size, engine));
    std::cout << "Sorted: ";
    print_array(generate_sorted_array(size));
    std::cout << "Reverse: ";
    print_array(generate_reverse_array(size));
}
