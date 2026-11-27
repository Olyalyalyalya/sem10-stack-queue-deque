#include "tasks.h"

#include <algorithm>
#include <cstddef>
#include <istream>
#include <optional>
#include <ostream>
#include <string>
#include <vector>

#include "deque.h"
#include "experiments.h"
#include "input.h"
#include "priority_queue.h"
#include "reverse.h"
#include "stack.h"

namespace sem10 {
namespace {

constexpr long long kMaxStackSize = 20;
constexpr long long kMaxValue = 1000000;
constexpr long long kMaxPriority = 100;
constexpr std::size_t kMaxTextLength = 30;

// Числа через пробел; для пустого списка - "(пусто)".
std::string format_list(const std::vector<long long>& items) {
    if (items.empty()) return "(пусто)";
    std::string text;
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i > 0) text += ' ';
        text += std::to_string(items[i]);
    }
    return text;
}

// Запрашивает номер пункта меню от 0 до max_item.
std::optional<long long> ask_choice(std::istream& in, std::ostream& out,
                                    long long max_item) {
    return read_integer(in, out,
                        "Выберите пункт меню (целое число от 0 до " +
                            std::to_string(max_item) + "): ",
                        0, max_item);
}

// Печатает пункты главного меню и запрашивает номер пункта.
std::optional<long long> ask_menu(std::istream& in, std::ostream& out,
                                  const std::vector<std::string>& lines,
                                  long long max_item) {
    out << "\n";
    for (const std::string& line : lines) out << line << "\n";
    return ask_choice(in, out, max_item);
}

std::string quoted(const std::string& text) { return "\"" + text + "\""; }

}  // namespace

void run_reverse_stack(std::istream& in, std::ostream& out) {
    out << "--- Задача 1. Стек в обратном порядке ---\n";
    const std::optional<long long> n =
        read_integer(in, out,
                     "Введите n - количество элементов входного стека (целое "
                     "число от 1 до " +
                         std::to_string(kMaxStackSize) + "): ",
                     1, kMaxStackSize);
    if (!n) return;

    Stack<long long> input;
    for (long long i = 1; i <= *n; ++i) {
        const std::optional<long long> value =
            read_integer(in, out,
                         "Элемент " + std::to_string(i) +
                             " (целое число, кладётся на вершину): ",
                         -kMaxValue, kMaxValue);
        if (!value) return;
        input.push(*value);
    }

    const std::vector<long long> before = input.top_to_bottom();
    Stack<long long> spare = input;  // копия для варианта без сохранения
    const ReverseResult<long long> kept = reverse_stack_keep(input);
    const std::vector<long long> after = kept.output.top_to_bottom();
    const long long count = *n;

    out << "Входной стек (сверху вниз): " << format_list(before) << "\n";
    out << "Выходной стек (сверху вниз): " << format_list(after) << "\n";
    out << "Входной стек после работы: " << format_list(input.top_to_bottom())
        << " (сохранён)\n";
    out << "Операций push: " << kept.ops.pushes << ", pop: " << kept.ops.pops
        << " (теория: 3n = " << 3 * count << ", 2n = " << 2 * count << ")\n";

    const ReverseResult<long long> plain = reverse_stack(spare);
    out << "Без сохранения входного стека: push " << plain.ops.pushes
        << ", pop " << plain.ops.pops << " (теория: n и n), входной стек: "
        << format_list(spare.top_to_bottom()) << "\n";

    const bool reversed =
        std::equal(before.begin(), before.end(), after.rbegin(), after.rend());
    out << (reversed ? "Проверка: порядок выходного стека обратен входному\n"
                     : "ОШИБКА: порядок выходного стека не обратен входному\n");
}

void run_priority_queue(std::istream& in, std::ostream& out) {
    out << "--- Задача 2. Очередь с приоритетом "
           "(больше число - выше приоритет) ---\n";
    const std::string menu =
        "1 - добавить, 2 - извлечь, 3 - показать первый, 4 - показать все, "
        "5 - размер, 0 - назад";
    PriorityQueue<std::string> queue;
    while (true) {
        out << menu << "\n";
        const std::optional<long long> choice = ask_choice(in, out, 5);
        if (!choice || *choice == 0) break;
        if (*choice == 1) {
            const std::optional<std::string> text = read_text(
                in, out,
                "Введите значение (текст до 30 символов): ", kMaxTextLength);
            if (!text) return;
            const std::optional<long long> priority = read_integer(
                in, out, "Введите приоритет (целое число от -100 до 100): ",
                -kMaxPriority, kMaxPriority);
            if (!priority) return;
            queue.push(*text, static_cast<int>(*priority));
            out << "Добавлено: " << quoted(*text) << " с приоритетом "
                << *priority << ". В очереди элементов: " << queue.size()
                << "\n";
        } else if (*choice == 2) {
            const std::optional<Entry<std::string>> entry = queue.pop();
            if (!entry) {
                out << "Очередь пуста - извлекать нечего.\n";
            } else {
                out << "Извлечено: " << quoted(entry->value) << " (приоритет "
                    << entry->priority
                    << "). Осталось элементов: " << queue.size() << "\n";
            }
        } else if (*choice == 3) {
            const std::optional<Entry<std::string>> entry = queue.top();
            if (!entry) {
                out << "Очередь пуста.\n";
            } else {
                out << "Первый элемент: " << quoted(entry->value)
                    << " (приоритет " << entry->priority
                    << "), из очереди не удалён\n";
            }
        } else if (*choice == 4) {
            const std::vector<Entry<std::string>> all =
                queue.in_extraction_order();
            if (all.empty()) out << "Очередь пуста.\n";
            for (std::size_t i = 0; i < all.size(); ++i) {
                out << i + 1 << ". " << quoted(all[i].value) << " (приоритет "
                    << all[i].priority << ")\n";
            }
        } else {
            out << "Размер очереди: " << queue.size() << "\n";
        }
    }
    out << "Возврат в главное меню.\n";
}

void run_deque(std::istream& in, std::ostream& out) {
    out << "--- Задача 3. Дек (двусторонняя очередь) ---\n";
    const std::string menu =
        "1 - push_front, 2 - push_back, 3 - pop_front, 4 - pop_back, "
        "5 - первый и последний, 6 - все элементы, 0 - назад";
    Deque<long long> deque;
    while (true) {
        out << menu << "\n";
        const std::optional<long long> choice = ask_choice(in, out, 6);
        if (!choice || *choice == 0) break;
        if (*choice == 1 || *choice == 2) {
            const std::optional<long long> value = read_integer(
                in, out, "Введите число (от -1000000 до 1000000): ", -kMaxValue,
                kMaxValue);
            if (!value) return;
            if (*choice == 1) {
                deque.push_front(*value);
            } else {
                deque.push_back(*value);
            }
            out << "Дек (начало -> конец): " << format_list(deque.to_vector())
                << "\n";
        } else if (*choice == 3 || *choice == 4) {
            const std::optional<long long> value =
                *choice == 3 ? deque.pop_front() : deque.pop_back();
            if (!value) {
                out << "Дек пуст - удалять нечего.\n";
            } else {
                out << "Удалено из " << (*choice == 3 ? "начала" : "конца")
                    << ": " << *value << "\n";
                out << "Дек (начало -> конец): "
                    << format_list(deque.to_vector()) << "\n";
            }
        } else if (*choice == 5) {
            const std::optional<long long> first = deque.front();
            const std::optional<long long> last = deque.back();
            if (!first || !last) {
                out << "Дек пуст.\n";
            } else {
                out << "Первый элемент: " << *first
                    << ", последний элемент: " << *last << "\n";
            }
        } else {
            out << "Дек (начало -> конец): " << format_list(deque.to_vector())
                << "\n";
            out << "Элементов: " << deque.size()
                << ", ёмкость буфера: " << deque.capacity()
                << ", удвоений буфера: " << deque.grow_count() << "\n";
        }
    }
    out << "Возврат в главное меню.\n";
}

void run_menu(std::istream& in, std::ostream& out) {
    out << "=== Семинар 10. Стек, очередь с приоритетом и дек ===\n";
    const std::vector<std::string> lines = {
        "1 - Задача 1: стек в обратном порядке",
        "2 - Задача 2: очередь с приоритетом", "3 - Задача 3: дек",
        "4 - Вычислительный эксперимент (таблицы)", "0 - Выход"};
    while (true) {
        const std::optional<long long> choice = ask_menu(in, out, lines, 4);
        if (!choice || *choice == 0) break;
        if (*choice == 1) {
            run_reverse_stack(in, out);
        } else if (*choice == 2) {
            run_priority_queue(in, out);
        } else if (*choice == 3) {
            run_deque(in, out);
        } else {
            run_all_experiments(out);
        }
    }
    out << "Программа завершена.\n";
}

}  // namespace sem10
