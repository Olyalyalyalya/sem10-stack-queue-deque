# sem10-stack-queue-deque

Семинар 10 (C++17): стек, очередь с приоритетом и дек.

## Задачи

1. **Стек в обратном порядке** - алгоритм получения выходного стека, в котором
   элементы входного стека расположены в обратном порядке (два варианта:
   с разрушением входного стека и с его сохранением).
2. **Очередь с приоритетом** - двоичная куча; при равных приоритетах элементы
   извлекаются в порядке добавления.
3. **Дек** - кольцевой буфер с добавлением и удалением с обоих концов.

Для каждой задачи есть диалоговая программа и таблица вычислительного
эксперимента (счётчики операций и время).

## Структура проекта

```
include/   заголовки: stack.h, reverse.h, priority_queue.h, deque.h,
           input.h, tasks.h, experiments.h, cli.h, common.h
src/       реализация: input.cpp, tasks.cpp, experiments.cpp, cli.cpp, main.cpp
tests/     manual_tests.cpp - проверочные сценарии (37 проверок)
CMakeLists.txt, .clang-format, .gitignore, README.md
```

## Сборка и запуск (Ubuntu / WSL)

Нужны: g++ 9 и новее, CMake 3.16+.

```bash
sudo apt install build-essential cmake clang-format git
cmake -S . -B build
cmake --build build
```

Программа собирается с флагами `-O2 -Wall -Wextra -Wpedantic -Werror`.

```bash
./build/sem10                  # меню с вводом данных
./build/sem10 --experiments    # таблицы эксперимента для всех задач
./build/sem10 --experiment 2   # таблица для одной задачи (1..3)
./build/manual_tests           # проверочные сценарии
```

## Форматирование

```bash
clang-format -i include/*.h src/*.cpp tests/*.cpp
```

## Обработка ошибок

Структуры данных возвращают `std::optional`: `pop` и `top` пустой структуры дают
`std::nullopt`. Функции ввода повторяют запрос при неверных данных и возвращают
`std::nullopt` только при конце ввода (Ctrl+D). Неверные параметры командной
строки выводят сообщение, справку и код возврата 1.
