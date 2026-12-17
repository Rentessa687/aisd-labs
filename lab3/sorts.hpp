#pragma once
#include <cstddef>
#include <vector>

struct stats {
    std::size_t comparison_count = 0;
    std::size_t copy_count = 0;
};

using SortFunction = stats (*)(std::vector<int>&);

// Count element comparisons and copies during sorting. Each swap counts as three copies.
stats selection_sort(std::vector<int>& values);
stats shell_sort(std::vector<int>& values);
stats natural_merge_sort(std::vector<int>& values);
