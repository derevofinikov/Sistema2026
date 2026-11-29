#pragma once
#ifndef QUEUEA_QUEUEA_HPP_20261121
#define QUEUEA_QUEUEA_HPP_20261121

#include <cstddef>
#include <cstdint>
#include <stdexcept>

class QueueA final {
public:
    using T = std::int64_t;
    
    QueueA() = default;
    QueueA(const QueueA& src);
    ~QueueA();
    QueueA& operator=(const QueueA& src);
    
    [[nodiscard]] bool is_empty() const noexcept; 
    void pop() noexcept;
    void push(const T val);
    void clear() noexcept;
    
    [[nodiscard]] T& top();
    [[nodiscard]] const T& top() const;

private:
    std::ptrdiff_t capacity_ = 0;
    std::ptrdiff_t count_ = 0;
    T* data_ = nullptr;
    std::ptrdiff_t head_ = 0;
    std::ptrdiff_t tail_ = 0;
    
    void swap(QueueA& src) noexcept;
};

#endif
