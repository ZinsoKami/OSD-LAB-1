#pragma once

#include <cmath>         // Чтение бесконечности (INFINITY)
#include <sstream>       // Запись и разбор значений
#include <stdexcept>     // Исключения при ошибках
#include <string>        // Хранение и обработка строк
#include <string_view>   // Текст и разделители без копирования
#include <type_traits>   // Выбор формата по типу значения

namespace ValueIO {

inline void writeQuoted(std::ostringstream& out, std::string_view text) {
    out << '"';
    for (char c : text) {
        if (c == '"' || c == '\\') {
            out << '\\';
        }
        out << c;
    }
    out << '"';
}

template<typename T>
void writeValue(std::ostringstream& out, const T& value) {
    // Кавычки отличают значение "#" от пустой ветви.
    if constexpr (std::is_same_v<T, std::string>) {
        writeQuoted(out, value);
    } else if constexpr (std::is_same_v<T, char>) {
        writeQuoted(out, std::string(1, value));
    } else {
        out << value;
    }
}

inline std::string readQuoted(std::istringstream& in) {
    if (in.get() != '"') {
        throw std::invalid_argument("Expected opening quote");
    }

    std::string text;
    char c;
    while (in.get(c)) {
        if (c == '"') return text;
        if (c == '\\') {
            if (!in.get(c) || (c != '"' && c != '\\')) {
                throw std::invalid_argument("Invalid escape sequence");
            }
        }
        text += c;
    }
    throw std::invalid_argument("Missing closing quote");
}

template<typename T>
T readValue(std::istringstream& in, std::string_view separators = "") {
    if constexpr (std::is_same_v<T, std::string>) {
        return readQuoted(in);
    } else if constexpr (std::is_same_v<T, char>) {
        std::string text = readQuoted(in);
        if (text.size() != 1) throw std::invalid_argument("Expected one character");
        return text[0];
    } else {
        std::string token;
        while (in.peek() != std::char_traits<char>::eof()) {
            char c = static_cast<char>(in.peek());
            if (std::string_view(" \t\r\n\v\f").find(c) != std::string_view::npos ||
                separators.find(c) != std::string_view::npos) break;
            token += c;
            in.get();
        }
        if (token.empty()) throw std::invalid_argument("Missing value");
        if constexpr (std::is_floating_point_v<T>) {
            if (token == "inf") return INFINITY;
            if (token == "-inf") return -INFINITY;
        }
        if constexpr (std::is_unsigned_v<T>) {
            if (token.front() == '-') throw std::invalid_argument("Negative unsigned key");
        }
        std::istringstream valueStream(token);
        T value{};
        if (!(valueStream >> value) || !valueStream.eof()) {
            throw std::invalid_argument("Invalid value");
        }
        return value;
    }
}

} // namespace ValueIO
