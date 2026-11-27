#pragma once
// Задача 3. Дек (двусторонняя очередь) на кольцевом буфере.
// Добавление и удаление с обоих концов выполняются за O(1) (амортизированно:
// при заполнении буфер удваивается). Тип T должен конструироваться без
// параметров. pop и чтение пустого дека возвращают std::nullopt.

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "common.h"

namespace sem10 {

template <typename T>
class Deque {
public:
    Deque() : buffer_(kStartCapacity) {}

    // Добавить в конец.
    void push_back(const T& value) {
        grow_if_full();
        buffer_[index(size_)] = value;
        ++size_;
    }

    // Добавить в начало: голова сдвигается назад по кольцу.
    void push_front(const T& value) {
        grow_if_full();
        head_ = (head_ + buffer_.size() - 1) % buffer_.size();
        buffer_[head_] = value;
        ++size_;
    }

    // Удалить из начала и вернуть элемент.
    std::optional<T> pop_front() {
        if (size_ == 0) return std::nullopt;
        T value = buffer_[head_];
        head_ = (head_ + 1) % buffer_.size();
        --size_;
        return value;
    }

    // Удалить из конца и вернуть элемент.
    std::optional<T> pop_back() {
        if (size_ == 0) return std::nullopt;
        T value = buffer_[index(size_ - 1)];
        --size_;
        return value;
    }

    // Первый и последний элементы без удаления.
    std::optional<T> front() const {
        if (size_ == 0) return std::nullopt;
        return buffer_[head_];
    }
    std::optional<T> back() const {
        if (size_ == 0) return std::nullopt;
        return buffer_[index(size_ - 1)];
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return buffer_.size(); }
    Count grow_count() const { return grows_; }  // сколько раз буфер удваивался

    // Элементы от начала к концу - для вывода на экран.
    std::vector<T> to_vector() const {
        std::vector<T> result;
        for (std::size_t i = 0; i < size_; ++i)
            result.push_back(buffer_[index(i)]);
        return result;
    }

private:
    static constexpr std::size_t kStartCapacity = 4;

    // Позиция i-го от начала элемента в буфере.
    std::size_t index(std::size_t i) const {
        return (head_ + i) % buffer_.size();
    }

    // Если буфер заполнен - удвоить его, выпрямив элементы с позиции 0.
    void grow_if_full() {
        if (size_ < buffer_.size()) return;
        std::vector<T> bigger(buffer_.size() * 2);
        for (std::size_t i = 0; i < size_; ++i) bigger[i] = buffer_[index(i)];
        buffer_ = std::move(bigger);
        head_ = 0;
        ++grows_;
    }

    std::vector<T> buffer_;
    std::size_t head_ = 0;  // позиция первого элемента
    std::size_t size_ = 0;
    Count grows_ = 0;
};

}  // namespace sem10
