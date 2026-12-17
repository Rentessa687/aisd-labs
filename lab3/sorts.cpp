#include "sorts.hpp"
#include "../lab2/linked_list.hpp"
#include <utility>

stats selection_sort(std::vector<int>& values) {
    LinkedList<int> list;
    for (int value : values) {
        list.push_tail(value);
    }

    stats result;
    for (auto current = list.begin(); current != list.end(); ++current) {
        auto minimum = current;
        auto candidate = current;
        ++candidate;
        while (candidate != list.end()) {
            ++result.comparison_count;
            if (*candidate < *minimum) {
                minimum = candidate;
            }
            ++candidate;
        }

        if (minimum != current) {
            std::swap(*current, *minimum);
            result.copy_count += 3;
        }
    }

    std::size_t index = 0;
    for (int value : list) {
        values[index] = value;
        ++index;
    }
    return result;
}

stats shell_sort(std::vector<int>& values) {
    stats result;
    for (std::size_t gap = values.size() / 2; gap > 0; gap /= 2) {
        for (std::size_t i = gap; i < values.size(); ++i) {
            int value = values[i];
            ++result.copy_count;
            std::size_t j = i;

            while (j >= gap) {
                ++result.comparison_count;
                if (values[j - gap] <= value) {
                    break;
                }
                values[j] = values[j - gap];
                ++result.copy_count;
                j -= gap;
            }

            values[j] = value;
            ++result.copy_count;
        }
    }
    return result;
}

// The run includes start and ends just before the returned index.
static std::size_t find_run_end(const std::vector<int>& values, std::size_t start, stats& result) {
    if (start >= values.size()) {
        return values.size();
    }

    std::size_t end = start + 1;
    while (end < values.size()) {
        ++result.comparison_count;
        if (values[end] < values[end - 1]) {
            break;
        }
        ++end;
    }
    return end;
}

static void merge_runs(const std::vector<int>& values, std::vector<int>& buffer,
                       std::size_t start, std::size_t middle, std::size_t end, stats& result) {
    std::size_t left = start;
    std::size_t right = middle;
    std::size_t write = start;

    while (left < middle && right < end) {
        ++result.comparison_count;
        if (values[left] <= values[right]) {
            buffer[write] = values[left];
            ++left;
        }
        else {
            buffer[write] = values[right];
            ++right;
        }
        ++write;
        ++result.copy_count;
    }

    while (left < middle) {
        buffer[write] = values[left];
        ++left;
        ++write;
        ++result.copy_count;
    }
    while (right < end) {
        buffer[write] = values[right];
        ++right;
        ++write;
        ++result.copy_count;
    }
}

stats natural_merge_sort(std::vector<int>& values) {
    stats result;
    if (values.size() < 2) {
        return result;
    }

    std::vector<int> buffer(values.size());
    std::size_t output_runs;
    do {
        output_runs = 0;
        std::size_t start = 0;
        while (start < values.size()) {
            std::size_t middle = find_run_end(values, start, result);
            if (start == 0 && middle == values.size()) {
                return result;
            }
            std::size_t end = find_run_end(values, middle, result);
            merge_runs(values, buffer, start, middle, end, result);
            ++output_runs;
            start = end;
        }
        values.swap(buffer);
    } while (output_runs > 1);
    return result;
}
