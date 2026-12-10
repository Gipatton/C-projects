#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

// A growable array, roughly modeled on std::vector.
// Elements are stored in a heap buffer that doubles when it fills up.
// T must be default-constructible because slots are created with new T[].
template <typename T>
class DynArray {
public:
    using value_type = T;
    using size_type = std::size_t;
    using iterator = T*;
    using const_iterator = const T*;

    DynArray() = default;

    explicit DynArray(size_type n, const T& value = T()) {
        reserve(n);
        for (size_type i = 0; i < n; ++i) push_back(value);
    }

    DynArray(std::initializer_list<T> items) {
        reserve(items.size());
        for (const T& item : items) push_back(item);
    }

    DynArray(const DynArray& other) {
        reserve(other.size_);
        for (size_type i = 0; i < other.size_; ++i) push_back(other.data_[i]);
    }

    DynArray(DynArray&& other) noexcept { swap(other); }

    // copy-and-swap: takes the argument by value, so both copy and move work
    DynArray& operator=(DynArray other) {
        swap(other);
        return *this;
    }

    ~DynArray() { delete[] data_; }

    void swap(DynArray& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    size_type size() const { return size_; }
    size_type capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void reserve(size_type newcap) {
        if (newcap <= capacity_) return;
        T* fresh = new T[newcap];
        for (size_type i = 0; i < size_; ++i) fresh[i] = std::move(data_[i]);
        delete[] data_;
        data_ = fresh;
        capacity_ = newcap;
    }

    void push_back(const T& value) {
        grow_if_full();
        data_[size_++] = value;
    }

    void push_back(T&& value) {
        grow_if_full();
        data_[size_++] = std::move(value);
    }

    void pop_back() {
        if (empty()) throw std::out_of_range("DynArray::pop_back on empty array");
        --size_;
    }

    void insert(size_type pos, const T& value) {
        if (pos > size_) throw std::out_of_range("DynArray::insert position");
        grow_if_full();
        for (size_type i = size_; i > pos; --i) data_[i] = std::move(data_[i - 1]);
        data_[pos] = value;
        ++size_;
    }

    void erase(size_type pos) {
        check_index(pos);
        for (size_type i = pos; i + 1 < size_; ++i) data_[i] = std::move(data_[i + 1]);
        --size_;
    }

    void clear() { size_ = 0; }

    T& at(size_type i) {
        check_index(i);
        return data_[i];
    }

    const T& at(size_type i) const {
        check_index(i);
        return data_[i];
    }

    T& operator[](size_type i) { return data_[i]; }
    const T& operator[](size_type i) const { return data_[i]; }

    T& front() { return at(0); }
    const T& front() const { return at(0); }
    T& back() { return at(size_ - 1); }
    const T& back() const { return at(size_ - 1); }

    T* data() { return data_; }
    const T* data() const { return data_; }

    iterator begin() { return data_; }
    iterator end() { return data_ + size_; }
    const_iterator begin() const { return data_; }
    const_iterator end() const { return data_ + size_; }

    bool operator==(const DynArray& other) const {
        return size_ == other.size_ && std::equal(begin(), end(), other.begin());
    }
    bool operator!=(const DynArray& other) const { return !(*this == other); }

private:
    void grow_if_full() {
        if (size_ == capacity_) reserve(capacity_ == 0 ? 4 : capacity_ * 2);
    }

    void check_index(size_type i) const {
        if (i >= size_) throw std::out_of_range("DynArray index out of range");
    }

    T* data_ = nullptr;
    size_type size_ = 0;
    size_type capacity_ = 0;
};

#endif
