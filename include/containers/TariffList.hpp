#pragma once

#include <stdexcept>

namespace mobile {

    
    template <typename T>
    class TariffList {
    public:
        using Iterator = T*;
        using ConstIterator = const T*;

        TariffList() : data_(nullptr), size_(0), capacity_(0) {}

        TariffList(const TariffList& other) : data_(nullptr), size_(0), capacity_(0) {
            if (other.size_ > 0) {
                data_ = new T[other.size_];
                capacity_ = other.size_;
                for (int i = 0; i < other.size_; ++i) {
                    data_[i] = other.data_[i];
                }
                size_ = other.size_;
            }
        }

        TariffList(TariffList&& other) noexcept
            : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }

        TariffList& operator=(const TariffList& other) {
            if (this != &other) {
                TariffList temp(other);
                swap(temp);
            }
            return *this;
        }

        TariffList& operator=(TariffList&& other) noexcept {
            if (this != &other) {
                delete[] data_;
                data_ = other.data_;
                size_ = other.size_;
                capacity_ = other.capacity_;
                other.data_ = nullptr;
                other.size_ = 0;
                other.capacity_ = 0;
            }
            return *this;
        }

        ~TariffList() {
            delete[] data_;
        }

        
        void pushBack(const T& value) {
            if (size_ >= capacity_) {
                int newCapacity = (capacity_ == 0) ? 4 : capacity_ * 2;
                reserve(newCapacity);
            }
            data_[size_++] = value;
        }

        
        void removeAt(int index) {
            if (index < 0 || index >= size_) {
                throw std::out_of_range("TariffList index out of range");
            }
            for (int i = index; i < size_ - 1; ++i) {
                data_[i] = data_[i + 1];
            }
            --size_;
        }

        
        int find(const T& value) const {
            for (int i = 0; i < size_; ++i) {
                if (data_[i] == value) {
                    return i;
                }
            }
            return -1;
        }

        
        bool contains(const T& value) const {
            return find(value) != -1;
        }

        void clear() {
            size_ = 0;
        }

        bool isEmpty() const {
            return size_ == 0;
        }

        int getSize() const {
            return size_;
        }

        T& at(int index) {
            if (index < 0 || index >= size_) {
                throw std::out_of_range("TariffList index out of range");
            }
            return data_[index];
        }

        const T& at(int index) const {
            if (index < 0 || index >= size_) {
                throw std::out_of_range("TariffList index out of range");
            }
            return data_[index];
        }

        Iterator begin() { return data_; }
        Iterator end() { return data_ + size_; }
        ConstIterator begin() const { return data_; }
        ConstIterator end() const { return data_ + size_; }

    private:
        void reserve(int newCapacity) {
            T* newData = new T[newCapacity];
            for (int i = 0; i < size_; ++i) {
                newData[i] = data_[i];
            }
            delete[] data_;
            data_ = newData;
            capacity_ = newCapacity;
        }

        void swap(TariffList& other) noexcept {
            T* tempData = data_;
            data_ = other.data_;
            other.data_ = tempData;

            int tempSize = size_;
            size_ = other.size_;
            other.size_ = tempSize;

            int tempCapacity = capacity_;
            capacity_ = other.capacity_;
            other.capacity_ = tempCapacity;
        }

        T* data_;
        int size_;
        int capacity_;
    };

} 