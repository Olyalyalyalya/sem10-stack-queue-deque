#pragma once
// Вычислительный эксперимент: счётчики операций и замер времени
// подтверждают теоретические оценки для стека, очереди и дека.

#include <iosfwd>

namespace sem10 {

inline constexpr int kExperimentCount = 3;

// Таблица эксперимента с номером number (1..3); false, если номер неверный.
bool run_experiment(int number, std::ostream& out);

// Все таблицы подряд.
void run_all_experiments(std::ostream& out);

}  // namespace sem10
