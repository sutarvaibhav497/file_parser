#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include <cstddef>
#include <map>
#include <string>
#include <variant>
#include <vector>
#include "parser.hpp"
struct JsonValue{
    using Object = std::map<std::string, JsonValue>;
    using Array = std::vector<JsonValue>;
    using Value = std::variant<std::nullptr_t,bool,double,std::string,Array,Object>;

    Value data{nullptr};
};

class JsonReader : public Parser{
    private:
        std::string raw_json_;
        size_t pos_{0};
        JsonValue root_;

        void skip_whitespace();
        char peek() const;
        char consume();

        JsonValue parse_value();
        JsonValue parse_object();
        JsonValue parse_array();
        std::string parse_string();
        JsonValue parse_number();
        JsonValue parse_literal();

        void print_value(const JsonValue& val, int indent) const;

    public:
        explicit JsonReader(const std::string& path);
        ~JsonReader() override = default;

        void read_file() override;
        void show_file() const override;
};

#endif
