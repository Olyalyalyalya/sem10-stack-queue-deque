#pragma once
// Стек (LIFO) на динамическом массиве.
// push, pop и top выполняются за O(1). Ошибки обрабатываются через
// std::optional: pop и top пустого стека возвращают std::nullopt.

#include <cstddef>
#include <optional>
#include <vector>

#include "common.h"

namespace sem10 {

template <typename T>
class Stack {
public:
    // Положить элемент на вершину стека.
    void push(const T& value) {
        items_.push_back(value);
        ++pushes_;
    }

    // Снять элемент с вершины; std::nullopt, если стек пуст.
    std::optional<T> pop() {
        if (items_.empty()) return std::nullopt;
        T value = items_.back();
        items_.pop_back();
        ++pops_;
        return value;
    }

    // Посмотреть вершину, не снимая её; std::nullopt, если стек пуст.
    std::optional<T> top() const {
        if (items_.empty()) return std::nullopt;
        return items_.back();
    }

    bool empty() const { return items_.empty(); }
    std::size_t size() const { return items_.size(); }

    // Сколько раз вызывались push и pop (для проверки теории).
    Count pushes() const { return pushes_; }
    Count pops() const { return pops_; }

    // Элементы сверху вниз - для вывода на экран.
    std::vector<T> top_to_bottom() const {
        return std::vector<T>(items_.rbegin(), items_.rend());
    }

private:
    std::vector<T> items_;
    Count pushes_ = 0;
    Count pops_ = 0;
};

}  // namespace sem10
