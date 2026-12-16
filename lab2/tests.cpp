#ifdef NDEBUG
#undef NDEBUG
#endif
#include "task.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>

template <typename Function>
bool throws_out_of_range(Function operation) {
    try {
        operation();
    } catch (const std::out_of_range&) {
        return true;
    }
    return false;
}

void test_push_and_pop() {
    LinkedList<int> list;
    assert(list.empty());
    assert(throws_out_of_range([&list] { list.pop_head(); }));
    list.push_tail(2);
    list.push_head(1);
    list.push_tail(3);
    assert(list.size() == 3 && list[0] == 1 && list[2] == 3);
    assert(throws_out_of_range([&list] { list[list.size()]; }));
    list.pop_tail();
    list.pop_head();
    assert(list.size() == 1 && list[0] == 2);
    list.pop_tail();
    assert(list.empty());
}

void test_copy() {
    LinkedList<int> original;
    original.push_tail(10);
    LinkedList<int> copy(original);
    LinkedList<int> assigned;
    assigned.push_tail(20);
    assigned = original;
    original[0] = 30;
    assert(copy.size() == 1 && copy[0] == 10);
    assert(assigned.size() == 1 && assigned[0] == 10);
}

void test_insert_list() {
    LinkedList<int> pair;
    pair.push_tail(1);
    pair.push_tail(2);
    LinkedList<int> list;
    list.push_tail(3);
    list.push_head(pair);
    list.push_tail(pair);
    pair.clear();
    assert(list.size() == 5 && list[2] == 3);
    assert(list[0] == 1 && list[1] == 2 && list[3] == 1 && list[4] == 2);
}

void test_delete_node() {
    LinkedList<int> list;
    const int values[] = {5, 1, 5, 5, 2, 5};
    for (int value : values) {
        list.push_tail(value);
    }
    list.delete_node(5);
    assert(list.size() == 2 && list[0] == 1 && list[1] == 2);
}

void test_random_constructor() {
    const LinkedList<double> a(5, 0.0, 1.0, 42);
    const LinkedList<double> b(5, 0.0, 1.0, 42);
    assert(a.size() == 5 && b.size() == 5);
    for (std::size_t i = 0; i < a.size(); ++i) {
        assert(a[i] >= 0.0 && a[i] < 1.0 && a[i] == b[i]);
    }
}

void test_remove_nth_from_end() {
    LinkedList<int> list;
    list.push_tail(10);
    list.push_tail(20);
    list.push_tail(30);
    list.push_tail(40);
    assert(throws_out_of_range([&list] { remove_nth_from_end(list, 0); }));
    assert(throws_out_of_range([&list] { remove_nth_from_end(list, 5); }));
    remove_nth_from_end(list, 2);
    assert(list.size() == 3 && list[1] == 20 && list[2] == 40);
    remove_nth_from_end(list, 3);
    assert(list.size() == 2 && list[0] == 20 && list[1] == 40);
    remove_nth_from_end(list, 1);
    assert(list.size() == 1 && list[0] == 20);
    remove_nth_from_end(list, 1);
    assert(list.empty());
}

int main() {
    test_push_and_pop();
    test_copy();
    test_insert_list();
    test_delete_node();
    test_random_constructor();
    test_remove_nth_from_end();
    std::cout << "All tests passed.\n";
}
