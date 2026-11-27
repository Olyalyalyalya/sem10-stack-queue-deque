// Семинар 10. Стек, очередь с приоритетом и дек.

#include <iostream>
#include <optional>

#include "cli.h"
#include "experiments.h"
#include "tasks.h"

int main(int argc, char* argv[]) {
    const std::optional<sem10::Options> options =
        sem10::parse_args(argc, argv, std::cerr);
    if (!options) {
        sem10::print_usage(std::cerr);
        return 1;
    }
    if (options->all_experiments) {
        sem10::run_all_experiments(std::cout);
    } else if (options->experiment != 0) {
        sem10::run_experiment(options->experiment, std::cout);
    } else {
        sem10::run_menu(std::cin, std::cout);
    }
    return 0;
}
