#include <fstream>
#include "command_type.h"

#ifndef PARSER
#define PARSER
class Parser {
    private:
        std::ifstream code;
        bool _hasMoreCommands = true;
        int _currentLineIndex = 0;
        std::string _currentLine;
    public:
        Parser(const std::string& fileName);
        bool hasMoreCommands();
        void advance();
        void reset();
        bool lineEmpty();
        CommandType commandType();
        std::string symbol();
        bool isNumeric(const std::string& s);
        int currentLineIndex();
        void parse_c(std::string* dest, std::string* comp, std::string* jump);
};
#endif