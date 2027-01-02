#ifndef INI_READER_H
#define INI_READER_H

#include <map>
#include <string>
#include "parser.hpp"

class IniReader : public Parser{
    private:
        std::map<std::string, std::map<std::string,std::string>> data_;
        static std::string trim(const std::string& str);
    public:
        IniReader() = default;
        explicit IniReader(const std::string& path);
        virtual ~IniReader() = default;

        void read_file() override;
        void show_file() const override;
};

#endif
