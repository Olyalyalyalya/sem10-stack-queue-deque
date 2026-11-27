// Проверочные сценарии семинара 10: типичные, граничные и некорректные данные.
// Запуск: ./build/manual_tests

#include <deque>
#include <iostream>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "cli.h"
#include "deque.h"
#include "input.h"
#include "priority_queue.h"
#include "reverse.h"
#include "stack.h"
#include "tasks.h"

namespace {

using Numbers = std::vector<int>;

int failed = 0;

void check(const std::string& name, bool ok) {
    std::cout << (ok ? "[OK] " : "[FAIL] ") << name << "\n";
    if (!ok) ++failed;
}

sem10::Stack<int> make_stack(const Numbers& values) {
    sem10::Stack<int> stack;
    for (const int value : values) stack.push(value);
    return stack;
}

std::vector<std::string> values_of(
    const std::vector<sem10::Entry<std::string>>& entries) {
    std::vector<std::string> values;
    for (const auto& entry : entries) values.push_back(entry.value);
    return values;
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

// Запускает диалог с заданным вводом и возвращает всё, что он напечатал.
template <typename F>
std::string dialog(F run, const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    run(in, out);
    return out.str();
}

std::optional<sem10::Options> parse(const std::vector<std::string>& args) {
    std::vector<const char*> argv = {"sem10"};
    for (const std::string& arg : args) argv.push_back(arg.c_str());
    std::ostringstream err;
    return sem10::parse_args(static_cast<int>(argv.size()), argv.data(), err);
}

void test_stack_and_reverse() {
    sem10::Stack<int> s = make_stack({1, 2, 3});
    check("Стек: push 1, 2, 3 -> pop даёт 3, 2, 1",
          s.pop() == 3 && s.pop() == 2 && s.pop() == 1);
    check("Стек: pop и top пустого стека -> std::nullopt",
          !s.pop() && !s.top());

    sem10::Stack<int> in = make_stack({1, 2, 3, 4, 5});
    const auto plain = sem10::reverse_stack(in);
    check(
        "Задача 1: {1..5} -> выходной стек сверху вниз 1 2 3 4 5, вход пуст",
        plain.output.top_to_bottom() == Numbers({1, 2, 3, 4, 5}) && in.empty());
    check("Задача 1: без сохранения push 5, pop 5",
          plain.ops.pushes == 5 && plain.ops.pops == 5);

    sem10::Stack<int> keep_in = make_stack({1, 2, 3, 4, 5});
    const auto kept = sem10::reverse_stack_keep(keep_in);
    check("Задача 1: с сохранением вход прежний (5 4 3 2 1), выход 1 2 3 4 5",
          keep_in.top_to_bottom() == Numbers({5, 4, 3, 2, 1}) &&
              kept.output.top_to_bottom() == Numbers({1, 2, 3, 4, 5}));
    check("Задача 1: с сохранением push 15 = 3n, pop 10 = 2n",
          kept.ops.pushes == 15 && kept.ops.pops == 10);

    sem10::Stack<int> one = make_stack({7});
    check("Задача 1: стек из одного элемента остаётся {7}",
          sem10::reverse_stack(one).output.top_to_bottom() == Numbers({7}));
    sem10::Stack<int> none;
    const auto empty_result = sem10::reverse_stack_keep(none);
    check("Задача 1: пустой стек -> пустой выходной, 0 операций",
          empty_result.output.empty() && empty_result.ops.pushes == 0 &&
              empty_result.ops.pops == 0);

    sem10::Stack<int> again = make_stack({1, 2, 3});
    auto once = sem10::reverse_stack(again);
    auto twice = sem10::reverse_stack(once.output);
    check("Задача 1: двойной разворот возвращает исходный порядок",
          twice.output.top_to_bottom() == Numbers({3, 2, 1}));
}

void test_priority_queue() {
    sem10::PriorityQueue<std::string> q;
    q.push("низкий", 1);
    q.push("высокий", 5);
    q.push("средний", 3);
    check("Очередь: порядок извлечения по приоритету 5, 3, 1",
          values_of(q.in_extraction_order()) ==
              std::vector<std::string>({"высокий", "средний", "низкий"}));
    check("Очередь: top и in_extraction_order не удаляют элементы",
          q.size() == 3 && q.top()->value == "высокий");

    sem10::PriorityQueue<std::string> same;
    same.push("a", 2);
    same.push("b", 2);
    same.push("c", 2);
    check("Очередь: равные приоритеты извлекаются в порядке добавления",
          values_of(same.in_extraction_order()) ==
              std::vector<std::string>({"a", "b", "c"}));

    sem10::PriorityQueue<std::string> negative;
    negative.push("x", -5);
    negative.push("y", 0);
    negative.push("z", -1);
    check("Очередь: отрицательные приоритеты 0, -1, -5",
          values_of(negative.in_extraction_order()) ==
              std::vector<std::string>({"y", "z", "x"}));

    sem10::PriorityQueue<std::string> none;
    check("Очередь: pop и top пустой очереди -> std::nullopt",
          !none.pop() && !none.top());

    std::mt19937 gen(5);
    sem10::PriorityQueue<int> big;
    for (int i = 0; i < 1000; ++i) big.push(i, static_cast<int>(gen() % 100));
    bool sorted = true;
    int last = 100;
    while (const auto entry = big.pop()) {
        if (entry->priority > last) sorted = false;
        last = entry->priority;
    }
    check("Очередь: 1000 случайных приоритетов извлекаются по убыванию",
          sorted && big.empty());
}

void test_deque() {
    sem10::Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_front(0);
    check("Дек: push_back 1, 2 и push_front 0 -> 0 1 2",
          d.to_vector() == Numbers({0, 1, 2}));
    check("Дек: front = 0, back = 2", d.front() == 0 && d.back() == 2);
    check("Дек: pop_front -> 0, pop_back -> 2, остался {1}",
          d.pop_front() == 0 && d.pop_back() == 2 &&
              d.to_vector() == Numbers({1}));
    d.pop_back();
    check("Дек: после удаления единственного элемента дек пуст",
          d.empty() && !d.front() && !d.back() && !d.pop_front() &&
              !d.pop_back());

    sem10::Deque<int> grow;
    for (int i = 0; i < 5; ++i) grow.push_back(i);
    check("Дек: 5 элементов не помещаются в 4 ячейки - буфер удвоен до 8",
          grow.capacity() == 8 && grow.grow_count() == 1);

    // сравнение со стандартным std::deque на 10000 случайных операций
    std::mt19937 gen(7);
    sem10::Deque<int> mine;
    std::deque<int> reference;
    bool same = true;
    for (int i = 0; i < 10000 && same; ++i) {
        const unsigned op = gen() % 4;
        if (op == 0) {
            mine.push_front(i);
            reference.push_front(i);
        } else if (op == 1) {
            mine.push_back(i);
            reference.push_back(i);
        } else if (op == 2 && !reference.empty()) {
            same = mine.pop_front() == reference.front();
            reference.pop_front();
        } else if (op == 3 && !reference.empty()) {
            same = mine.pop_back() == reference.back();
            reference.pop_back();
        }
    }
    same =
        same && mine.to_vector() == Numbers(reference.begin(), reference.end());
    check("Дек: 10000 случайных операций дают то же, что std::deque", same);
}

void test_input() {
    check("Ввод: \"abc\", \"12x\", \"\", \"2,5\" отклонены",
          !sem10::parse_integer("abc") && !sem10::parse_integer("12x") &&
              !sem10::parse_integer("") && !sem10::parse_integer("2,5"));
    check("Ввод: слишком большое число отклонено без падения",
          !sem10::parse_integer("99999999999999999999"));
    check(
        "Ввод: \" 42 \" -> 42, \"-7\" -> -7",
        sem10::parse_integer(" 42 ") == 42 && sem10::parse_integer("-7") == -7);

    std::istringstream in("abc\n0\n7\n");
    std::ostringstream out;
    const auto value = sem10::read_integer(in, out, "n: ", 1, 10);
    check("Ввод: abc и 0 отклонены с сообщениями, принято 7",
          value == 7 && contains(out.str(), "нужно целое число") &&
              contains(out.str(), "от 1 до 10"));

    std::istringstream empty_in("");
    std::ostringstream empty_out;
    check("Ввод: конец ввода -> std::nullopt, без зависания",
          !sem10::read_integer(empty_in, empty_out, "n: ", 1, 10));

    std::istringstream text_in("\n   \nзадача\n");
    std::ostringstream text_out;
    check("Ввод: пустая строка отклонена, принято \"задача\"",
          sem10::read_text(text_in, text_out, "s: ", 30) == "задача" &&
              contains(text_out.str(), "не должна быть пустой"));
    check("Ввод: utf8_length(\"Привет\") = 6",
          sem10::utf8_length("Привет") == 6);
}

void test_dialogs_and_cli() {
    const std::string first = dialog(sem10::run_reverse_stack, "3\n1\n2\n3\n");
    check("Диалог 1: ввод 1, 2, 3 -> выходной стек 1 2 3",
          contains(first, "Выходной стек (сверху вниз): 1 2 3") &&
              contains(first, "Проверка: порядок выходного стека обратен"));
    const std::string bad =
        dialog(sem10::run_reverse_stack, "abc\n0\n21\n2\n5\n6\n");
    check("Диалог 1: abc, 0 и 21 отклонены, затем n = 2 принято",
          contains(bad, "от 1 до 20") &&
              contains(bad, "Выходной стек (сверху вниз): 5 6"));
    const std::string queue = dialog(sem10::run_priority_queue,
                                     "1\nзадача А\n3\n1\nзадача Б\n9\n2\n0\n");
    check("Диалог 2: извлекается элемент с приоритетом 9",
          contains(queue, "Извлечено: \"задача Б\" (приоритет 9)"));
    const std::string deque = dialog(sem10::run_deque, "2\n10\n1\n5\n4\n0\n");
    check("Диалог 3: push_back 10, push_front 5, pop_back -> 10",
          contains(deque, "Дек (начало -> конец): 5 10") &&
              contains(deque, "Удалено из конца: 10"));
    check("Меню: неверный пункт 9 отклонён, 0 завершает программу",
          contains(dialog(sem10::run_menu, "9\n0\n"), "Программа завершена."));
    check("Меню: конец ввода посреди задачи не вешает программу",
          contains(dialog(sem10::run_menu, "2\n1\n"), "Программа завершена."));

    check(
        "Параметры: без параметров -> меню",
        parse({}) && !parse({})->all_experiments && parse({})->experiment == 0);
    check("Параметры: --experiments и --experiment 2 приняты",
          parse({"--experiments"})->all_experiments &&
              parse({"--experiment", "2"})->experiment == 2);
    check("Параметры: --experiment 9, abc, без значения и --speed отклонены",
          !parse({"--experiment", "9"}) && !parse({"--experiment", "abc"}) &&
              !parse({"--experiment"}) && !parse({"--speed", "1"}));
}

}  // namespace

int main() {
    std::cout << "=== Проверочные сценарии семинара 10 ===\n";
    test_stack_and_reverse();
    test_priority_queue();
    test_deque();
    test_input();
    test_dialogs_and_cli();
    if (failed == 0) {
        std::cout << "Все проверки пройдены\n";
        return 0;
    }
    std::cout << "Не пройдено проверок: " << failed << "\n";
    return 1;
}
