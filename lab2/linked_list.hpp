#pragma once
#include <cstddef>
#include <ostream>
#include <random>
#include <stdexcept>
#include <type_traits>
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

    Node* node_at(std::size_t index) const {
        if (index >= size()) {
            throw std::out_of_range("Index is out of range");
        }
        if (index == size() - 1) {
            return tail_;
        }
        Node* current = head_;
        for (std::size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }

    void insert_after(Node* previous, const LinkedList& other) {
        if (other.empty()) {
            return;
        }
        LinkedList copy(other);
        if (previous == nullptr) {
            copy.tail_->next = head_;
            head_ = copy.head_;
        }
        else {
            copy.tail_->next = previous->next;
            previous->next = copy.head_;
        }
        if (copy.tail_->next == nullptr) {
            tail_ = copy.tail_;
        }
        size_ += copy.size_;

        // The inserted nodes now belong to this list.
        copy.head_ = nullptr;
        copy.tail_ = nullptr;
        copy.size_ = 0;
    }

public:
    class Iterator {
    private:
        Node* current_;

        friend class LinkedList;
        explicit Iterator(Node* node) : current_(node) {}

    public:
        T& operator*() const {
            return current_->data;
        }

        Iterator& operator++() {
            current_ = current_->next;
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }
    };

    LinkedList() = default;

    LinkedList(std::size_t count, T low, T high,
               std::mt19937::result_type seed = std::random_device{}()) : LinkedList() {
        static_assert(std::is_arithmetic_v<T>, "Random generation requires a numeric type");
        if (low > high) {
            throw std::invalid_argument("Lower bound exceeds upper bound");
        }

        std::mt19937 engine(seed);
        using distribution_type = std::conditional_t<std::is_floating_point_v<T>,
            std::uniform_real_distribution<T>,
            std::uniform_int_distribution<std::common_type_t<T, int>>>;
        distribution_type distribution(low, high);
        for (std::size_t i = 0; i < count; ++i) {
            push_tail(static_cast<T>(distribution(engine)));
        }
    }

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

    Iterator begin() {
        return Iterator(head_);
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    T& operator[](std::size_t index) {
        return node_at(index)->data;
    }

    const T& operator[](std::size_t index) const {
        return node_at(index)->data;
    }

    void push_head(const T& value) {
        Node* node = new Node{value, head_};
        if (empty()) {
            tail_ = node;
        }
        head_ = node;
        ++size_;
    }

    void push_head(const LinkedList& other) {
        insert_after(nullptr, other);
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

    void push_tail(const LinkedList& other) {
        insert_after(tail_, other);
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

    void delete_node(const T& value) {
        while (head_ != nullptr && head_->data == value) {
            pop_head();
        }

        Node* current = head_;
        while (current != nullptr && current->next != nullptr) {
            Node* next = current->next;
            if (next->data == value) {
                current->next = next->next;
                if (next == tail_) {
                    tail_ = current;
                }
                delete next;
                --size_;
            }
            else {
                current = next;
            }
        }
    }

    void erase(std::size_t index) {
        if (index >= size()) {
            throw std::out_of_range("Index is out of range");
        }
        if (index == 0) {
            pop_head();
            return;
        }
        if (index == size() - 1) {
            pop_tail();
            return;
        }
        Node* previous = node_at(index - 1);
        Node* node = previous->next;
        previous->next = node->next;
        delete node;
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
