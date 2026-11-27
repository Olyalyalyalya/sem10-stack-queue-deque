#pragma once
// Диалоговые программы задач семинара 10 и главное меню.
// Все функции читают из in и пишут в out, поэтому их можно проверять тестами.

#include <iosfwd>

namespace sem10 {

// Задача 1: ввод входного стека и получение выходного в обратном порядке.
void run_reverse_stack(std::istream& in, std::ostream& out);

// Задача 2: меню работы с очередью с приоритетом.
void run_priority_queue(std::istream& in, std::ostream& out);

// Задача 3: меню работы с деком.
void run_deque(std::istream& in, std::ostream& out);

// Главное меню: задачи 1-3, эксперимент, выход.
void run_menu(std::istream& in, std::ostream& out);

}  // namespace sem10
