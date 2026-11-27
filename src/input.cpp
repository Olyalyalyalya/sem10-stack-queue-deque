#include "input.h"

#include <charconv>
#include <istream>
#include <ostream>
#include <system_error>

namespace sem10 {

std::string trim(const std::string& text) {
    const char* spaces = " \t\r\n";
    const std::size_t first = text.find_first_not_of(spaces);
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

std::size_t utf8_length(const std::string& text) {
    std::size_t length = 0;
    for (const char c : text) {
        // байты вида 10xxxxxx - продолжение символа, их не считаем
        if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) ++length;
    }
    return length;
}

std::optional<long long> parse_integer(const std::string& text) {
    const std::string clean = trim(text);
    if (clean.empty()) return std::nullopt;
    long long value = 0;
    const char* begin = clean.data();
    const char* end = begin + clean.size();
    const auto [stop, error] = std::from_chars(begin, end, value);
    if (error != std::errc() || stop != end) return std::nullopt;
    return value;
}

std::optional<long long> read_integer(std::istream& in, std::ostream& out,
                                      const std::string& prompt,
                                      long long min_value,
                                      long long max_value) {
    std::string line;
    while (true) {
        out << prompt;
        if (!std::getline(in, line)) return std::nullopt;  // конец ввода
        const std::optional<long long> value = parse_integer(line);
        if (!value) {
            out << "Ошибка: нужно целое число, а введено: \"" << trim(line)
                << "\". Попробуйте ещё раз.\n";
        } else if (*value < min_value || *value > max_value) {
            out << "Ошибка: число должно быть от " << min_value << " до "
                << max_value << ". Попробуйте ещё раз.\n";
        } else {
            return value;
        }
    }
}

std::optional<std::string> read_text(std::istream& in, std::ostream& out,
                                     const std::string& prompt,
                                     std::size_t max_length) {
    std::string line;
    while (true) {
        out << prompt;
        if (!std::getline(in, line)) return std::nullopt;  // конец ввода
        const std::string text = trim(line);
        if (text.empty()) {
            out << "Ошибка: строка не должна быть пустой. Попробуйте ещё "
                   "раз.\n";
        } else if (utf8_length(text) > max_length) {
            out << "Ошибка: строка длиннее " << max_length
                << " символов. Попробуйте ещё раз.\n";
        } else {
            return text;
        }
    }
}

}  // namespace sem10
