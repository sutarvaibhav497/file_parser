#include "../include/ini_reader.hpp"
#include <iostream>
#include <memory>

int main() {
    try {
        std::unique_ptr<Parser> parser = std::make_unique<IniReader>("/home/vaibhav/cpp_projects/file_parser/data/data.ini");
        parser->read_file();
        parser->show_file();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
