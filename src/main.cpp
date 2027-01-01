#include "../include/csv_reader.hpp"
#include <iostream>
#include <memory>

int main() {
    try {
        std::unique_ptr<Parser> parser = std::make_unique<CsvReader>("/home/vaibhav/cpp_projects/file_parser/data/data.csv");
        parser->read_file();
        parser->show_file();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
