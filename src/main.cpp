#include "../include/ini_reader.hpp"
#include "../include/parser.hpp"
#include "../include/json_reader.hpp"
#include "../include/csv_reader.hpp"
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

std::unique_ptr<Parser> create_parser(const std::string& path){
    std::string ext = fs::path(path).extension().string();
    if (ext == ".ini") return std::make_unique<IniReader>(path);
    if (ext == ".csv") return std::make_unique<CsvReader>(path);
    if (ext == ".json") return std::make_unique<JsonReader>(path);

    throw std::invalid_argument("Unsupported file extension "+ext);
}

int main(int argc, char* argv[]){
    if (argc < 2) {
        std::cerr << "Usage: ./file_parser <path_to_file>\n";
        return 1;
    }

    try {
        std::unique_ptr<Parser> parser = create_parser(argv[1]);
        parser->read_file();
        parser->show_file();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
