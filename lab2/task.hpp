#pragma once
#include "linked_list.hpp"
#include <cstddef>
#include <stdexcept>

template <typename T>
void remove_nth_from_end(LinkedList<T>& list, std::size_t n) {
    if (n == 0 || n > list.size()) {
        throw std::out_of_range("Position from the end is out of range");
    }
    list.erase(list.size() - n);
}
