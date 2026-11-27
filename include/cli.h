#pragma once
// Разбор параметров командной строки.

#include <iosfwd>
#include <optional>

namespace sem10 {

struct Options {
    bool all_experiments = false;  // --experiments
    int experiment = 0;            // --experiment K (0 - не задан)
};

// Разбирает параметры; при ошибке пишет сообщение в err и возвращает nullopt.
std::optional<Options> parse_args(int argc, const char* const* argv,
                                  std::ostream& err);

// Справка по параметрам.
void print_usage(std::ostream& out);

}  // namespace sem10
