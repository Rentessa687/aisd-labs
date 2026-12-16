#pragma once
#include <cstddef>

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next = nullptr;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

public:
    LinkedList() = default;

    std::size_t size() const {
        return size_;
    }

    bool empty() const {
        return size() == 0;
    }
};
