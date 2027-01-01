#ifndef CSV_READER_H
#define CSV_READER_H

#include "./parser.hpp"
#include <vector>


class CsvReader : public Parser{
	private:
		std::vector<std::vector<std::string>> file_content_;

	public:
		CsvReader(const std::string& path);
		~CsvReader() = default;

		void read_file() override;
		void show_file() const override;
};

#endif
