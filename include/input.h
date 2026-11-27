#pragma once
// Устойчивый ввод: строка читается целиком, проверяется и при ошибке
// запрашивается заново. Конец ввода (Ctrl+D) - это std::nullopt.

#include <cstddef>
#include <iosfwd>
#include <optional>
#include <string>

namespace sem10 {

// Убирает пробелы и табуляции по краям строки.
std::string trim(const std::string& text);

// Число символов в строке UTF-8 (русская буква занимает 2 байта).
std::size_t utf8_length(const std::string& text);

// Разбирает целое число; std::nullopt, если в строке не только число.
std::optional<long long> parse_integer(const std::string& text);

// Запрашивает целое число из диапазона [min_value, max_value].
std::optional<long long> read_integer(std::istream& in, std::ostream& out,
                                      const std::string& prompt,
                                      long long min_value, long long max_value);

// Запрашивает непустую строку не длиннее max_length символов.
std::optional<std::string> read_text(std::istream& in, std::ostream& out,
                                     const std::string& prompt,
                                     std::size_t max_length);

}  // namespace sem10
