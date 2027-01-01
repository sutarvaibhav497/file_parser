#ifndef PARSER_H
#define PARSER_H

#include <fstream>
#include <string>

class Parser{
	protected:
		std::string file_path_;
		std::ifstream file_;

	public:
		Parser() = default;
		explicit Parser(const std::string& path);
		virtual ~Parser() = default;

		virtual void read_file() = 0;
		virtual void show_file() const = 0;
};

#endif
