#pragma once
#include <cstddef>
#include <ostream>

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
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() {
        clear();
    }

    std::size_t size() const {
        return size_;
    }

    bool empty() const {
        return size() == 0;
    }

    void push_head(const T& value) {
        Node* node = new Node{value, head_};
        if (empty()) {
            tail_ = node;
        }
        head_ = node;
        ++size_;
    }

    void push_tail(const T& value) {
        Node* node = new Node{value};
        if (empty()) {
            head_ = node;
        }
        else {
            tail_->next = node;
        }
        tail_ = node;
        ++size_;
    }

    void clear() {
        while (head_ != nullptr) {
            Node* node = head_;
            head_ = head_->next;
            delete node;
        }
        tail_ = nullptr;
        size_ = 0;
    }

    friend std::ostream& operator<<(std::ostream& os, const LinkedList& list) {
        os << "[";
        const Node* current = list.head_;
        while (current != nullptr) {
            os << current->data;
            if (current->next != nullptr) {
                os << ", ";
            }
            current = current->next;
        }
        os << "]";
        return os;
    }
};
