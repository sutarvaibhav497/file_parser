#include "../include/json_reader.hpp"
#include <iostream>
#include <cctype>
#include <csignal>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>


JsonReader::JsonReader(const std::string& path) : Parser(path){}

void JsonReader::skip_whitespace(){
    while (pos_ < raw_json_.size() &&
            std::isspace(static_cast<unsigned char>(raw_json_[pos_]))) {
            ++pos_;
    }
}

char JsonReader::peek() const{
    if (pos_ >= raw_json_.size()) {
        throw std::runtime_error("Unexpected end of JSON input");
    }

    return raw_json_[pos_];
}

char JsonReader::consume(){
    if (pos_ >= raw_json_.size()) {
        throw std::runtime_error("Unexpected end of JSON input");
    }

    return raw_json_[pos_++];
}

void JsonReader::read_file(){
    if (!file_.is_open()) {
        throw std::runtime_error("Failed to open JSON file"+ file_path_);
    }

    std::ostringstream buffer;
    buffer << file_.rdbuf();
    raw_json_ = buffer.str();
    pos_ = 0;

    root_ = parse_value();

    skip_whitespace();

    if (pos_ != raw_json_.size()) {
        throw std::runtime_error("Unexpected trailing character in JSON at index "+std::to_string(pos_));
    }    
}

JsonValue JsonReader::parse_value(){
    skip_whitespace();
    char c = peek();

    if (c == '{') return parse_object();
    if (c == '[') return parse_array();
    if (c == '"') return JsonValue{parse_string()};
    if (c == 't' || c == 'f' || c == 'n') return parse_literal();
    if (c == '-' || std::isdigit(static_cast<unsigned char>(c))){
        return parse_number();
    }

    throw std::runtime_error(std::string("Unexpected token '")+ c + "' at index "+ std::to_string(pos_));
}

JsonValue JsonReader::parse_object(){
    consume();
    JsonValue::Object obj;

    skip_whitespace();

    if (peek() == '}') {
        consume();
        return JsonValue{std::move(obj)};
    }

    while (true) {
        skip_whitespace();
        if (peek() != '"') {
            throw std::runtime_error("Expected string key in object at index "+ std::to_string(pos_));
        }

        std::string key = parse_string();
        skip_whitespace();
        if (consume() != ':') {
            throw std::runtime_error("Expected ':' after key "+key+"'");
        }

        JsonValue val = parse_value();
        obj[std::move(key)] = std::move(val);

        skip_whitespace();
        char next = consume();
        if (next == '}') break;
        if (next != ',') {
            throw std::runtime_error("Expected ',' or '}' in object at index "+ std::to_string(pos_));
        }
    }

    return JsonValue{std::move(obj)};
}

JsonValue JsonReader::parse_array() {
    consume(); // consume '['
    JsonValue::Array arr;
    skip_whitespace();

    if (peek() == ']') {
        consume();
        return JsonValue{std::move(arr)};
    }

    while (true) {
        arr.push_back(parse_value());

        skip_whitespace();
        char next = consume();
        if (next == ']') break;
        if (next != ',') {
            throw std::runtime_error("Expected ',' or ']' in array at index " +
                                     std::to_string(pos_));
        }
    }

    return JsonValue{std::move(arr)};
}

std::string JsonReader::parse_string() {
    consume(); // consume opening '"'
    std::string result;

    while (pos_ < raw_json_.size()) {
        char c = consume();
        if (c == '"') {
            return result;
        }
        if (c == '\\') {
            char escaped = consume();
            switch (escaped) {
                case '"':  result += '"';  break;
                case '\\': result += '\\'; break;
                case '/':  result += '/';  break;
                case 'b':  result += '\b'; break;
                case 'f':  result += '\f'; break;
                case 'n':  result += '\n'; break;
                case 'r':  result += '\r'; break;
                case 't':  result += '\t'; break;
                default:
                    throw std::runtime_error("Unsupported escape sequence '\\" +
                                             std::string(1, escaped) + "'");
            }
        } else {
            result += c;
        }
    }

    throw std::runtime_error("Unterminated string literal in JSON");
}

JsonValue JsonReader::parse_number() {
    size_t start = pos_;
    if (peek() == '-') consume();

    if (pos_ >= raw_json_.size() ||
        !std::isdigit(static_cast<unsigned char>(peek()))) {
        throw std::runtime_error("Invalid number format at index " + std::to_string(start));
    }

    while (pos_ < raw_json_.size() &&
           std::isdigit(static_cast<unsigned char>(raw_json_[pos_]))) {
        ++pos_;
    }

    if (pos_ < raw_json_.size() && raw_json_[pos_] == '.') {
        ++pos_;
        while (pos_ < raw_json_.size() &&
               std::isdigit(static_cast<unsigned char>(raw_json_[pos_]))) {
            ++pos_;
        }
    }

    if (pos_ < raw_json_.size() &&
        (raw_json_[pos_] == 'e' || raw_json_[pos_] == 'E')) {
        ++pos_;
        if (pos_ < raw_json_.size() &&
            (raw_json_[pos_] == '+' || raw_json_[pos_] == '-')) {
            ++pos_;
        }
        while (pos_ < raw_json_.size() &&
               std::isdigit(static_cast<unsigned char>(raw_json_[pos_]))) {
            ++pos_;
        }
    }

    std::string num_str = raw_json_.substr(start, pos_ - start);
    return JsonValue{std::stod(num_str)};
}

JsonValue JsonReader::parse_literal() {
    if (raw_json_.compare(pos_, 4, "true") == 0) {
        pos_ += 4;
        return JsonValue{true};
    }
    if (raw_json_.compare(pos_, 5, "false") == 0) {
        pos_ += 5;
        return JsonValue{false};
    }
    if (raw_json_.compare(pos_, 4, "null") == 0) {
        pos_ += 4;
        return JsonValue{nullptr};
    }
    throw std::runtime_error("Invalid literal at index " + std::to_string(pos_));
}

void JsonReader::show_file() const {
    print_value(root_, 0);
    std::cout << '\n';
}

void JsonReader::print_value(const JsonValue& val, int indent) const {
    std::string pad(static_cast<size_t>(indent), ' ');
    std::string inner_pad(static_cast<size_t>(indent + 2), ' ');

    std::visit([&](const auto& arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::nullptr_t>) {
            std::cout << "null";
        } else if constexpr (std::is_same_v<T, bool>) {
            std::cout << (arg ? "true" : "false");
        } else if constexpr (std::is_same_v<T, double>) {
            std::cout << arg;
        } else if constexpr (std::is_same_v<T, std::string>) {
            std::cout << '"' << arg << '"';
        } else if constexpr (std::is_same_v<T, JsonValue::Array>) {
            if (arg.empty()) {
                std::cout << "[]";
                return;
            }
            std::cout << "[\n";
            for (size_t i = 0; i < arg.size(); ++i) {
                std::cout << inner_pad;
                print_value(arg[i], indent + 2);
                if (i + 1 < arg.size()) std::cout << ',';
                std::cout << '\n';
            }
            std::cout << pad << ']';
        } else if constexpr (std::is_same_v<T, JsonValue::Object>) {
            if (arg.empty()) {
                std::cout << "{}";
                return;
            }
            std::cout << "{\n";
            size_t count = 0;
            for (const auto& [k, v] : arg) {
                std::cout << inner_pad << '"' << k << "\": ";
                print_value(v, indent + 2);
                if (++count < arg.size()) std::cout << ',';
                std::cout << '\n';
            }
            std::cout << pad << '}';
        }
    }, val.data);
}






