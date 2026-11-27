#pragma once
// Задача 1. Получение выходного стека, в котором элементы входного стека
// расположены в обратном порядке. Используются только push и pop.

#include <optional>

#include "common.h"
#include "stack.h"

namespace sem10 {

// Сколько операций выполнил алгоритм.
struct StackOps {
    Count pushes = 0;
    Count pops = 0;
};

template <typename T>
struct ReverseResult {
    Stack<T> output;  // выходной стек
    StackOps ops;     // число выполненных операций push и pop
};

// Вариант 1: входной стек разбирается и после работы остаётся пустым.
// Каждый элемент снимается с input и кладётся в output: n pop и n push.
// Элемент, лежавший на вершине input, окажется на дне output.
template <typename T>
ReverseResult<T> reverse_stack(Stack<T>& input) {
    ReverseResult<T> result;
    const Count pushes_before = input.pushes();
    const Count pops_before = input.pops();
    while (std::optional<T> value = input.pop()) result.output.push(*value);
    result.ops.pushes =
        (input.pushes() - pushes_before) + result.output.pushes();
    result.ops.pops = (input.pops() - pops_before) + result.output.pops();
    return result;
}

// Вариант 2: входной стек сохраняется. Элементы снимаются с input и
// кладутся в output и во вспомогательный стек helper, затем возвращаются
// из helper обратно в input: 2n pop и 3n push.
template <typename T>
ReverseResult<T> reverse_stack_keep(Stack<T>& input) {
    ReverseResult<T> result;
    Stack<T> helper;
    const Count pushes_before = input.pushes();
    const Count pops_before = input.pops();
    while (std::optional<T> value = input.pop()) {
        result.output.push(*value);
        helper.push(*value);
    }
    while (std::optional<T> value = helper.pop()) input.push(*value);
    result.ops.pushes = (input.pushes() - pushes_before) +
                        result.output.pushes() + helper.pushes();
    result.ops.pops =
        (input.pops() - pops_before) + result.output.pops() + helper.pops();
    return result;
}

}  // namespace sem10
