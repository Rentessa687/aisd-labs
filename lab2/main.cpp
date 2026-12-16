#include "task.hpp"
#include <iostream>
#include <limits>

void run_demo() {
    std::cout << "=== Linked list operations ===\n";
    LinkedList<int> list(5, 10, 99, 42);
    std::cout << "Random list (seed 42): " << list << "\n";
    std::cout << "Size: " << list.size() << "\n";

    list.push_head(1);
    list.push_tail(2);
    std::cout << "After push_head(1) and push_tail(2): " << list << "\n";
    list.pop_head();
    list.pop_tail();
    std::cout << "After pop_head() and pop_tail(): " << list << "\n";

    LinkedList<int> copy(list);
    copy[0] = 100;
    std::cout << "Copy after changing copy[0]: " << copy << "\n";
    std::cout << "Original first element: " << list[0] << "\n";

    LinkedList<int> extra;
    extra.push_tail(3);
    extra.push_tail(4);
    std::cout << "Second list: " << extra << "\n";
    list.push_head(extra);
    std::cout << "After push_head(extra): " << list << "\n";
    list.push_tail(extra);
    std::cout << "After push_tail(extra): " << list << "\n";
    list.delete_node(3);
    std::cout << "After delete_node(3): " << list << "\n";

    copy = list;
    list.clear();
    std::cout << "Original empty after clear(): " << std::boolalpha << list.empty() << "\n";
    std::cout << "Assigned copy: " << copy << "\n";
}

int main() {
    run_demo();

    std::cout << "\n=== Remove the nth element from the end ===\n";
    LinkedList<int> list;
    for (int value = 10; value <= 50; value += 10) {
        list.push_tail(value);
    }
    std::cout << "Before: " << list << "\n";
    while (true) {
        std::cout << "Enter a position from the end (1 to " << list.size() << ", 1 = last): ";
        int position;
        if ((std::cin >> position) && position > 0 &&
            static_cast<std::size_t>(position) <= list.size()) {
            remove_nth_from_end(list, static_cast<std::size_t>(position));
            std::cout << "After:  " << list << "\n";
            return 0;
        }
        std::cout << "Invalid input. Enter one whole number in the given range.\n";
        if (std::cin.eof() || std::cin.bad()) {
            return 1;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
