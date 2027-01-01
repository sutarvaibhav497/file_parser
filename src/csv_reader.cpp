#include "../include/csv_reader.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cerrno>
#include <cstring>

CsvReader::CsvReader(const std::string& path): Parser(path){}

void CsvReader::read_file(){
	std::ifstream file(file_path_);
	if(!file_.is_open()){
		throw std::runtime_error("Failed to open CSV file "+file_path_);
	}

	file_content_.clear();
	std::string line;

	while(std::getline(file_,line)){
		if(!line.empty() && line.back() == '\r'){
			line.pop_back();
		}

		if(line.empty()){
			continue;
		}

		std::vector<std::string> row;
		std::stringstream ss(line);
		std::string cell;

		while(std::getline(ss,cell,',')){
			row.push_back(cell);
		}

		if(!line.empty() && line.back() == ','){
			row.push_back("");
		}

		file_content_.push_back(std::move(row));
	}
}

void CsvReader::show_file() const {
	for(const auto& row : file_content_){
		for(size_t i = 0; i < row.size(); ++i){
			std::cout << row[i] << (i+1 < row.size() ? "|" : "");
		}

		std::cout << "\n";
	}
}
