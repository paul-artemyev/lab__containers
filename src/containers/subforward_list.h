#ifndef SUBFORWARD_LIST_H
#define SUBFORWARD_LIST_H

#include <cstddef>
#include <stdexcept>

template<typename T>
class subforward_list {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n = nullptr) : data(d), next(n) {}
    };

    Node* head_;
    size_t size_;

public:
    subforward_list() : head_(nullptr), size_(0) {}

    ~subforward_list() {
        clear();
    }

    subforward_list(const subforward_list& other) : head_(nullptr), size_(0) {
        Node** current = &head_;
        for (Node* node = other.head_; node != nullptr; node = node->next) {
            *current = new Node(node->data);
            current = &((*current)->next);
        }
        size_ = other.size_;
    }

    subforward_list& operator=(const subforward_list& other) {
        if (this != &other) {
            clear();
            Node** current = &head_;
            for (Node* node = other.head_; node != nullptr; node = node->next) {
                *current = new Node(node->data);
                current = &((*current)->next);
            }
            size_ = other.size_;
        }
        return *this;
    }

    void push_front(const T& value) {
        head_ = new Node(value, head_);
        ++size_;
    }

    void pop_front() {
        if (head_) {
            Node* tmp = head_;
            head_ = head_->next;
            delete tmp;
            --size_;
        }
    }

    void clear() {
        while (head_) {
            Node* tmp = head_;
            head_ = head_->next;
            delete tmp;
        }
        size_ = 0;
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    T& front() {
        if (!head_) throw std::runtime_error("front: list is empty");
        return head_->data;
    }

    const T& front() const {
        if (!head_) throw std::runtime_error("front: list is empty");
        return head_->data;
    }

    // Iterator support
    class iterator {
    private:
        Node* current_;
    public:
        iterator(Node* node) : current_(node) {}
        T& operator*() { return current_->data; }
        iterator& operator++() { current_ = current_->next; return *this; }
        bool operator!=(const iterator& other) const { return current_ != other.current_; }
    };

    iterator begin() { return iterator(head_); }
    iterator end() { return iterator(nullptr); }
};

#endif // SUBFORWARD_LIST_H
