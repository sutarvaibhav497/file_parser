#include "../include/ini_reader.hpp"
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

IniReader::IniReader(const std::string& path) : Parser(path){}

std::string IniReader::trim(const std::string& str){
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {return "";}
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

void IniReader::read_file(){
    if (!file_.is_open()) {
        throw std::runtime_error("Error: Could not open INI file at "+ file_path_);
    }

    data_.clear();

    std::string line;
    std::string current_section = "";

    while (std::getline(file_,line)) {
        line = trim(line);

        if (line.empty() || line[0] == ';' || line[0] == '#') {
            continue;
        }

        if (line.front() == '[' && line.back() == ']') {
            current_section = trim(line.substr(1,line.size()-2));
        }
        else {
            size_t eq_pos = line.find('=');
            if (eq_pos != std::string::npos) {
                std::string key = trim(line.substr(0,eq_pos));
                std::string value = trim(line.substr(eq_pos+1));
                data_[current_section][key] = value;
            }
        }
    }
    file_.close();
}

void IniReader::show_file() const {
    if (data_.empty()) {
        std::cout << "No INI data loaded.\n";
        return;
    }

    for (const auto& [section, entries] : data_) {
        if (!section.empty()) {
            std::cout << "[" << section << "]\n";
        }
        for (const auto& [key, value] : entries) {
            std::cout << "  " << key << " = " << value << '\n';
        }
    }
}
