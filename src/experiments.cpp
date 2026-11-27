#include "experiments.h"

#include <chrono>
#include <iomanip>
#include <ostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "common.h"
#include "deque.h"
#include "priority_queue.h"
#include "reverse.h"
#include "stack.h"

namespace sem10 {
namespace {

using Clock = std::chrono::high_resolution_clock;
constexpr int kRepeats = 3;

volatile Count sink =
    0;  // результат вычислений, чтобы их не выбросил компилятор

// Среднее время одного вызова f в миллисекундах: 1 прогрев + kRepeats замеров.
template <typename F>
double average_ms(F f) {
    f();  // прогревочный вызов не считается
    const auto start = Clock::now();
    for (int r = 0; r < kRepeats; ++r) f();
    const auto end = Clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count() /
           kRepeats;
}

std::string fixed(double value, int digits) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(digits) << value;
    return text.str();
}

// Отношение времени к времени для вдвое меньшего размера.
std::string ratio_text(double current, double previous) {
    return previous > 0.0 ? fixed(current / previous, 2) : "-";
}

int floor_log2(Count n) {
    int result = 0;
    for (; n > 1; n /= 2) ++result;
    return result;
}

void experiment_reverse_stack(std::ostream& out) {
    out << "=== Эксперимент 1. Стек в обратном порядке: операции и время ===\n";
    out << "n | push | pop | Всего | 5n | Время, мс | t(n)/t(n/2)\n";
    bool all_ok = true;
    double previous = 0.0;
    for (const Count n : {100000ULL, 200000ULL, 400000ULL, 800000ULL}) {
        Stack<int> input;
        for (Count i = 0; i < n; ++i) input.push(static_cast<int>(i));
        const ReverseResult<int> result = reverse_stack_keep(input);
        const Count total = result.ops.pushes + result.ops.pops;
        all_ok = all_ok && total == 5 * n && result.output.top() == 0 &&
                 input.top() == static_cast<int>(n - 1);
        const double time = average_ms([&input] {
            const ReverseResult<int> r = reverse_stack_keep(input);
            sink = sink + r.output.size();
        });
        out << n << " | " << result.ops.pushes << " | " << result.ops.pops
            << " | " << total << " | " << 5 * n << " | " << fixed(time, 3)
            << " | " << ratio_text(time, previous) << "\n";
        previous = time;
    }
    out << (all_ok ? "Проверка: операций ровно 5n, порядок обращён, вход "
                     "сохранён\n"
                   : "ОШИБКА: счётчики или порядок элементов не совпали\n");
}

void experiment_priority_queue(std::ostream& out) {
    out << "=== Эксперимент 2. Очередь с приоритетом: сравнения и время ===\n";
    out << "n | Сравнений при вставке | Сравнений при извлечении | "
           "2n*floor(log2 n) | Время, мс | t(n)/t(n/2)\n";
    std::mt19937 gen(10);
    std::uniform_int_distribution<int> dist(0, 1000000);
    bool all_ok = true;
    double previous = 0.0;
    for (const Count n : {25000ULL, 50000ULL, 100000ULL, 200000ULL}) {
        std::vector<int> priorities(n);
        for (int& p : priorities) p = dist(gen);

        PriorityQueue<int> queue;
        for (Count i = 0; i < n; ++i)
            queue.push(static_cast<int>(i), priorities[i]);
        const Count insert_comparisons = queue.comparisons();
        bool sorted = true;
        int last = 1000001;
        while (const std::optional<Entry<int>> entry = queue.pop()) {
            if (entry->priority > last) sorted = false;
            last = entry->priority;
        }
        const Count extract_comparisons =
            queue.comparisons() - insert_comparisons;
        const Count bound = 2 * n * static_cast<Count>(floor_log2(n));
        all_ok = all_ok && sorted && extract_comparisons <= bound;

        const double time = average_ms([&priorities, n] {
            PriorityQueue<int> q;
            for (Count i = 0; i < n; ++i)
                q.push(static_cast<int>(i), priorities[i]);
            Count taken = 0;
            while (q.pop()) ++taken;
            sink = sink + taken;
        });
        out << n << " | " << insert_comparisons << " | " << extract_comparisons
            << " | " << bound << " | " << fixed(time, 2) << " | "
            << ratio_text(time, previous) << "\n";
        previous = time;
    }
    out << (all_ok
                ? "Проверка: порядок извлечения верный, сравнений при "
                  "извлечении не больше 2n*floor(log2 n)\n"
                : "ОШИБКА: порядок извлечения или оценка сравнений нарушены\n");
}

void experiment_deque(std::ostream& out) {
    out << "=== Эксперимент 3. Дек: удвоения буфера и время ===\n";
    out << "n | Операций | Удвоений буфера | Теория | Ёмкость | Время, мс | "
           "t(n)/t(n/2)\n";
    bool all_ok = true;
    double previous = 0.0;
    for (const Count n : {1000000ULL, 2000000ULL, 4000000ULL, 8000000ULL}) {
        Deque<int> deque;
        for (Count i = 0; i < n; ++i) {
            if (i % 2 == 0) {
                deque.push_back(static_cast<int>(i));
            } else {
                deque.push_front(static_cast<int>(i));
            }
        }
        const Count grows = deque.grow_count();
        const std::size_t capacity = deque.capacity();
        Count expected = 0;  // сколько раз нужно удвоить буфер из 4 ячеек
        for (Count cap = 4; cap < n; cap *= 2) ++expected;
        Count popped = 0;
        while (!deque.empty()) {
            if (popped % 2 == 0) {
                deque.pop_front();
            } else {
                deque.pop_back();
            }
            ++popped;
        }
        all_ok = all_ok && grows == expected && popped == n;

        const double time = average_ms([n] {
            Deque<int> d;
            for (Count i = 0; i < n; ++i) {
                if (i % 2 == 0) {
                    d.push_back(static_cast<int>(i));
                } else {
                    d.push_front(static_cast<int>(i));
                }
            }
            Count taken = 0;
            while (!d.empty()) {
                if (taken % 2 == 0) {
                    d.pop_front();
                } else {
                    d.pop_back();
                }
                ++taken;
            }
            sink = sink + taken;
        });
        out << n << " | " << 2 * n << " | " << grows << " | " << expected
            << " | " << capacity << " | " << fixed(time, 1) << " | "
            << ratio_text(time, previous) << "\n";
        previous = time;
    }
    out << (all_ok
                ? "Проверка: число удвоений равно теоретическому, дек "
                  "опустошён полностью\n"
                : "ОШИБКА: число удвоений или число извлечённых элементов\n");
}

}  // namespace

bool run_experiment(int number, std::ostream& out) {
    if (number == 1) {
        experiment_reverse_stack(out);
    } else if (number == 2) {
        experiment_priority_queue(out);
    } else if (number == 3) {
        experiment_deque(out);
    } else {
        return false;
    }
    return true;
}

void run_all_experiments(std::ostream& out) {
    for (int number = 1; number <= kExperimentCount; ++number) {
        if (number > 1) out << "\n";
        run_experiment(number, out);
    }
}

}  // namespace sem10
