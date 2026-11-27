#include "cli.h"

#include <ostream>
#include <string>

#include "experiments.h"
#include "input.h"

namespace sem10 {

std::optional<Options> parse_args(int argc, const char* const* argv,
                                  std::ostream& err) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--experiments") {
            options.all_experiments = true;
        } else if (arg == "--experiment") {
            if (i + 1 >= argc) {
                err << "Ошибка: после --experiment нужно указать значение\n";
                return std::nullopt;
            }
            const std::string value = argv[++i];
            const std::optional<long long> number = parse_integer(value);
            if (!number || *number < 1 || *number > kExperimentCount) {
                err << "Ошибка: номер эксперимента должен быть от 1 до "
                    << kExperimentCount << ", а введено: " << value << "\n";
                return std::nullopt;
            }
            options.experiment = static_cast<int>(*number);
        } else {
            err << "Ошибка: неизвестный параметр " << arg << "\n";
            return std::nullopt;
        }
    }
    return options;
}

void print_usage(std::ostream& out) {
    out << "Использование: ./sem10 [--experiments | --experiment 1..3]\n"
        << "  без параметров   меню с вводом данных\n"
        << "  --experiments    таблицы эксперимента для всех задач\n"
        << "  --experiment K   таблица для задачи K (1..3)\n";
}

}  // namespace sem10
