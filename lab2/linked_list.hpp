#pragma once
#include <cstddef>
#include <ostream>
#include <stdexcept>
#include <utility>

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

    LinkedList(const LinkedList& other) : LinkedList() {
        const Node* current = other.head_;
        while (current != nullptr) {
            push_tail(current->data);
            current = current->next;
        }
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this == &other) {
            return *this;
        }
        LinkedList copy(other);
        std::swap(head_, copy.head_);
        std::swap(tail_, copy.tail_);
        std::swap(size_, copy.size_);
        return *this;
    }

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

    void pop_head() {
        if (empty()) {
            throw std::out_of_range("Cannot remove an element from an empty list");
        }
        Node* node = head_;
        head_ = head_->next;
        delete node;
        --size_;
        if (empty()) {
            tail_ = nullptr;
        }
    }

    void pop_tail() {
        if (size() <= 1) {
            pop_head();
            return;
        }
        Node* current = head_;
        while (current->next != tail_) {
            current = current->next;
        }
        delete tail_;
        tail_ = current;
        tail_->next = nullptr;
        --size_;
    }

    void clear() {
        while (!empty()) {
            pop_head();
        }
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
