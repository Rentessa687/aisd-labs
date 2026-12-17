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
