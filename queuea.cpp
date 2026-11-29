#include "queuea.hpp"
#include <utility>

QueueA::QueueA(const QueueA& src) { 
    capacity_ = src.capacity_;
    count_ = src.count_;
    head_ = src.head_;
    tail_ = src.tail_;
    if (capacity_ > 0) {
        data_ = new T[capacity_];
        for (std::ptrdiff_t i = 0; i < capacity_; ++i) {
            data_[i] = src.data_[i];
        }
    } else {
        data_ = nullptr;
    }
}

QueueA::~QueueA() {
    if (data_ != nullptr) {
        delete[] data_;
    }
}

QueueA& QueueA::operator=(const QueueA& src) {
    if (this == &src) {
        return *this;
    }
    delete[] data_;
    capacity_ = src.capacity_;
    count_ = src.count_;
    head_ = src.head_;
    tail_ = src.tail_;
    if (capacity_ > 0) {
        data_ = new T[capacity_];
        for (std::ptrdiff_t i = 0; i < capacity_; ++i) {
            data_[i] = src.data_[i];
        }
    } else {
        data_ = nullptr;
    }
    return *this;
}

bool QueueA::is_empty() const noexcept {
    if (count_ == 0) {
        return true;
    } else {
        return false;
    }
}

void QueueA::pop() noexcept {
    if (is_empty() == true) {
        return;
    } else {
        head_ += 1;
        if (head_ == capacity_) {
            head_ = 0;
        }
        count_ -= 1;
    }
}

void QueueA::push(const T val) {
    if (capacity_ == count_) {
        std::ptrdiff_t new_capacity;
        if (capacity_ == 0) {
            new_capacity = 2;
        } else {
            new_capacity = capacity_ * 2;
        }
        
        T* new_data = new T[new_capacity];
        
        for (std::ptrdiff_t i = 0; i < count_; ++i) {
            std::ptrdiff_t old_index = head_ + i;
            if (old_index >= capacity_) {
                old_index -= capacity_;
            }
            new_data[i] = data_[old_index];
        }
        
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
        head_ = 0;
        tail_ = count_;
    }
    
    data_[tail_] = val;
    tail_ += 1;
    if (tail_ == capacity_) {
        tail_ = 0;
    }
    count_ += 1;
}

T& QueueA::top() {
    if (is_empty() == true) {
        throw std::out_of_range("Queue is empty");
    } else {
        return data_[head_];
    }
}

const T& QueueA::top() const {
    if (is_empty() == true) {
        throw std::out_of_range("Queue is empty");
    } else {
        return data_[head_];
    }
}

void QueueA::clear() noexcept {
    delete[] data_;
    data_ = nullptr;
    count_ = 0;
    capacity_ = 0;
    head_ = 0;
    tail_ = 0;
}

void QueueA::swap(QueueA& src) noexcept {
    std::ptrdiff_t temp_capacity = capacity_;
    capacity_ = src.capacity_;
    src.capacity_ = temp_capacity;

    std::ptrdiff_t temp_count = count_;
    count_ = src.count_;
    src.count_ = temp_count;

    T* temp_data = data_;
    data_ = src.data_;
    src.data_ = temp_data; 

    std::ptrdiff_t temp_head = head_;
    head_ = src.head_;
    src.head_ = temp_head;

    std::ptrdiff_t temp_tail = tail_;
    tail_ = src.tail_;
    src.tail_ = temp_tail;
}
