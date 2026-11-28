#pragma once

namespace mobile {

// Свой двусвязный список для хранения элементов
template <typename T>
class TariffList {
private:
    struct Node {
        T value;
        Node* prev;
        Node* next;

        explicit Node(const T& val) : value(val), prev(nullptr), next(nullptr) {}
    };

public:
    class Iterator {
    public:
        explicit Iterator(Node* current) : current_(current) {}

        T& operator*() const { return current_->value; }
        T* operator->() const { return &current_->value; }

        Iterator& operator++() {
            if (current_ != nullptr) {
                current_ = current_->next;
            }
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const Iterator& other) const {
            return current_ != other.current_;
        }

    private:
        Node* current_;
    };

    class ConstIterator {
    public:
        explicit ConstIterator(const Node* current) : current_(current) {}

        const T& operator*() const { return current_->value; }
        const T* operator->() const { return &current_->value; }

        ConstIterator& operator++() {
            if (current_ != nullptr) {
                current_ = current_->next;
            }
            return *this;
        }

        bool operator==(const ConstIterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const ConstIterator& other) const {
            return current_ != other.current_;
        }

    private:
        const Node* current_;
    };

    TariffList() : head_(nullptr), tail_(nullptr), size_(0) {}

    TariffList(const TariffList& other) : head_(nullptr), tail_(nullptr), size_(0) {
        for (ConstIterator it = other.begin(); it != other.end(); ++it) {
            pushBack(*it);
        }
    }

    TariffList& operator=(const TariffList& other) {
        if (this != &other) {
            clear();
            for (ConstIterator it = other.begin(); it != other.end(); ++it) {
                pushBack(*it);
            }
        }
        return *this;
    }

    ~TariffList() {
        clear();
    }

    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (tail_ == nullptr) {
            head_ = node;
            tail_ = node;
        } else {
            node->prev = tail_;
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    void clear() {
        Node* current = head_;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    bool isEmpty() const {
        return size_ == 0;
    }

    int getSize() const {
        return size_;
    }

    T& at(int index) {
        Node* current = head_;
        for (int i = 0; i < index && current != nullptr; ++i) {
            current = current->next;
        }
        return current->value;
    }

    const T& at(int index) const {
        const Node* current = head_;
        for (int i = 0; i < index && current != nullptr; ++i) {
            current = current->next;
        }
        return current->value;
    }

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }
    ConstIterator begin() const { return ConstIterator(head_); }
    ConstIterator end() const { return ConstIterator(nullptr); }

private:
    Node* head_;
    Node* tail_;
    int size_;
};

} 
