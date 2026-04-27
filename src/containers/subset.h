#ifndef SUBSET_H
#define SUBSET_H

#include <cstddef>

template<typename T>
class subset {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node* parent;

        Node(const T& d) : data(d), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root_;
    size_t size_;

    void clear_recursive(Node* node) {
        if (node) {
            clear_recursive(node->left);
            clear_recursive(node->right);
            delete node;
        }
    }

    Node* copy_recursive(Node* node, Node* parent) {
        if (!node) return nullptr;
        Node* new_node = new Node(node->data);
        new_node->parent = parent;
        new_node->left = copy_recursive(node->left, new_node);
        new_node->right = copy_recursive(node->right, new_node);
        return new_node;
    }

public:
    subset() : root_(nullptr), size_(0) {}

    ~subset() {
        clear();
    }

    subset(const subset& other) : root_(nullptr), size_(0) {
        root_ = copy_recursive(other.root_, nullptr);
        size_ = other.size_;
    }

    subset& operator=(const subset& other) {
        if (this != &other) {
            clear();
            root_ = copy_recursive(other.root_, nullptr);
            size_ = other.size_;
        }
        return *this;
    }

    void insert(const T& value) {
        Node* new_node = new Node(value);

        if (!root_) {
            root_ = new_node;
            ++size_;
            return;
        }

        Node* current = root_;
        Node* parent = nullptr;

        while (current) {
            parent = current;
            if (value < current->data) {
                current = current->left;
            } else if (value > current->data) {
                current = current->right;
            } else {
                delete new_node;
                return; // duplicate not allowed
            }
        }

        new_node->parent = parent;
        if (value < parent->data) {
            parent->left = new_node;
        } else {
            parent->right = new_node;
        }
        ++size_;
    }

    bool contains(const T& value) const {
        Node* current = root_;
        while (current) {
            if (value < current->data) {
                current = current->left;
            } else if (value > current->data) {
                current = current->right;
            } else {
                return true;
            }
        }
        return false;
    }

    void clear() {
        clear_recursive(root_);
        root_ = nullptr;
        size_ = 0;
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    // Iterator for inorder traversal
    class iterator {
    private:
        Node* current_;

        Node* find_min(Node* node) {
            while (node && node->left) {
                node = node->left;
            }
            return node;
        }

        Node* find_successor(Node* node) {
            if (node->right) {
                return find_min(node->right);
            }
            Node* parent = node->parent;
            while (parent && node == parent->right) {
                node = parent;
                parent = parent->parent;
            }
            return parent;
        }

    public:
        iterator(Node* node) : current_(node) {}

        T& operator*() { return current_->data; }

        iterator& operator++() {
            current_ = find_successor(current_);
            return *this;
        }

        bool operator!=(const iterator& other) const {
            return current_ != other.current_;
        }
    };

    iterator begin() { return iterator(find_min(root_)); }
    iterator end() { return iterator(nullptr); }

private:
    Node* find_min(Node* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }
};

#endif // SUBSET_H
