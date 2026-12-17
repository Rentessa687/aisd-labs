#ifdef NDEBUG
#undef NDEBUG
#endif
#include "sorts.hpp"
#include <cassert>
#include <iostream>

using SortFunction = stats (*)(std::vector<int>&);

void check_sort(SortFunction sort, std::vector<int> values, const std::vector<int>& expected) {
    sort(values);
    assert(values == expected);
}

void check_stats(SortFunction sort, std::vector<int> values, stats expected) {
    stats result = sort(values);
    assert(result.comparison_count == expected.comparison_count);
    assert(result.copy_count == expected.copy_count);
}

void test_sort(SortFunction sort) {
    check_sort(sort, {}, {});
    check_sort(sort, {7}, {7});
    check_sort(sort, {1, 2, 3, 4}, {1, 2, 3, 4});
    check_sort(sort, {4, 3, 2, 1}, {1, 2, 3, 4});
    check_sort(sort, {3, 3, 3}, {3, 3, 3});
    check_sort(sort, {2, -1, 0, 2, -1}, {-1, -1, 0, 2, 2});
    check_sort(sort, {2, 5, 8, 1, 4, 7, 3, 6}, {1, 2, 3, 4, 5, 6, 7, 8});

    check_stats(sort, {}, {0, 0});
    check_stats(sort, {7}, {0, 0});
}

void test_stats() {
    const std::vector<int> sorted = {1, 2, 3, 4};
    check_stats(selection_sort, sorted, {6, 0});
    check_stats(shell_sort, sorted, {5, 10});
    check_stats(natural_merge_sort, sorted, {3, 0});

    const std::vector<int> mixed = {5, 2, 8, 1};
    check_stats(selection_sort, mixed, {6, 6});
    check_stats(shell_sort, mixed, {7, 14});
    check_stats(natural_merge_sort, mixed, {9, 8});
}

int main() {
    test_sort(selection_sort);
    test_sort(shell_sort);
    test_sort(natural_merge_sort);
    test_stats();
    std::cout << "All tests passed.\n";
}
