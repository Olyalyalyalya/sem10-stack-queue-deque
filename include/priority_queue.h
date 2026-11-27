#pragma once
// Задача 2. Очередь с приоритетом на двоичной куче.
// Первым извлекается элемент с наибольшим приоритетом; при равных
// приоритетах - тот, который был добавлен раньше (порядок FIFO).
// push и pop выполняются за O(log n), top - за O(1).

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "common.h"

namespace sem10 {

// Элемент очереди: значение и его приоритет.
template <typename T>
struct Entry {
    T value;
    int priority;
};

template <typename T>
class PriorityQueue {
public:
    // Добавить значение с приоритетом: элемент встаёт в конец кучи и
    // «всплывает» вверх, пока родитель не станет важнее.
    void push(const T& value, int priority) {
        heap_.push_back(Node{Entry<T>{value, priority}, next_order_++});
        sift_up(heap_.size() - 1);
    }

    // Извлечь самый важный элемент; std::nullopt, если очередь пуста.
    std::optional<Entry<T>> pop() {
        if (heap_.empty()) return std::nullopt;
        Entry<T> result = heap_.front().entry;
        heap_.front() = heap_.back();
        heap_.pop_back();
        if (!heap_.empty()) sift_down(0);
        return result;
    }

    // Посмотреть самый важный элемент, не извлекая его.
    std::optional<Entry<T>> top() const {
        if (heap_.empty()) return std::nullopt;
        return heap_.front().entry;
    }

    bool empty() const { return heap_.empty(); }
    std::size_t size() const { return heap_.size(); }

    // Сколько раз сравнивались элементы (для проверки оценки O(log n)).
    Count comparisons() const { return comparisons_; }

    // Все элементы в порядке извлечения; сама очередь не меняется.
    std::vector<Entry<T>> in_extraction_order() const {
        PriorityQueue<T> copy = *this;
        std::vector<Entry<T>> result;
        while (std::optional<Entry<T>> entry = copy.pop()) {
            result.push_back(*entry);
        }
        return result;
    }

private:
    struct Node {
        Entry<T> entry;
        Count order;  // порядковый номер добавления - для равных приоритетов
    };

    // true, если a должен быть извлечён раньше b.
    bool before(const Node& a, const Node& b) {
        ++comparisons_;
        if (a.entry.priority != b.entry.priority) {
            return a.entry.priority > b.entry.priority;
        }
        return a.order < b.order;
    }

    void sift_up(std::size_t i) {
        while (i > 0) {
            const std::size_t parent = (i - 1) / 2;
            if (!before(heap_[i], heap_[parent])) break;
            std::swap(heap_[i], heap_[parent]);
            i = parent;
        }
    }

    void sift_down(std::size_t i) {
        while (true) {
            const std::size_t left = 2 * i + 1;
            const std::size_t right = left + 1;
            std::size_t best = i;
            if (left < heap_.size() && before(heap_[left], heap_[best])) {
                best = left;
            }
            if (right < heap_.size() && before(heap_[right], heap_[best])) {
                best = right;
            }
            if (best == i) break;
            std::swap(heap_[i], heap_[best]);
            i = best;
        }
    }

    std::vector<Node> heap_;
    Count next_order_ = 0;
    Count comparisons_ = 0;
};

}  // namespace sem10
