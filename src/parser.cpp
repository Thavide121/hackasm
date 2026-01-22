#include "parser.h"
#include <fstream>
#include <iostream>
#include <algorithm>

Parser::Parser(const std::string& fileName) : code(fileName) {
    if (!code) {
        throw std::runtime_error("Error opening file");
    }
};

bool Parser::hasMoreCommands() {
    return _hasMoreCommands;
}

void Parser::advance() {
    if (getline(code, _currentLine)) {
        _hasMoreCommands = true;
    } else {
        _hasMoreCommands = false;
    }
    _currentLine.erase(remove(_currentLine.begin(), _currentLine.end(), ' '), _currentLine.end());

    // remove comment if present
    size_t commentIndex = _currentLine.find('/');
    if(commentIndex != std::string::npos &&         // there is comment
        commentIndex != _currentLine.size()-1 &&    // slash is not at end pos
        _currentLine[commentIndex+1] == '/')        // another slash next
    {
        _currentLine = _currentLine.substr(0, commentIndex);
    }

    _currentLineIndex++;
}

int Parser::currentLineIndex() {
    return _currentLineIndex;
}

void Parser::reset() {
    _currentLineIndex = 0;
    code.clear();
    code.seekg(0, std::ios::beg);
}


bool Parser::lineEmpty() {
    return _currentLine.empty();
}

CommandType Parser::commandType() {
    if(_currentLine.empty()) throw std::runtime_error("Empty command has no type");

    if(_currentLine[0] == '@') {
        return CommandType::A;
    } else if(_currentLine[0] == '(') {
        if(_currentLine.back() != ')') {
            throw std::runtime_error("Error in formatting of L COMMAND");
        }
        return CommandType::L;
    } else {
        return CommandType::C;
    }
}

std::string Parser::symbol() {
    CommandType type = commandType();
    if(type == CommandType::A) {
        return _currentLine.substr(1);
    } else if(type == CommandType::L) {
        return _currentLine.substr(1, _currentLine.length() - 2);
    } else {
        throw std::runtime_error("Can't get symbol from C COMMAND");
    }
}

bool Parser::isNumeric(const std::string& s) {
    return !s.empty() &&
           std::all_of(s.begin(), s.end(),
               [](unsigned char c) { return std::isdigit(c); });
}

void Parser::parse_c(std::string* dest, std::string* comp, std::string* jump) {
    if(commandType() != CommandType::C) {
        throw std::runtime_error("Non C COMMAND getting parsed");
    }

    size_t destIndex = _currentLine.find('=');
    size_t jumpIndex = _currentLine.find(';');

    //dest
    if(destIndex != std::string::npos) {
        *dest = _currentLine.substr(0, destIndex);
    } else {
        *dest = "";
    }

    // comp
    size_t compStart = (destIndex != std::string::npos) ? destIndex + 1 : 0;
    size_t compEnd = (jumpIndex != std::string::npos) ? jumpIndex : _currentLine.length();
    *comp = _currentLine.substr(compStart, compEnd - compStart);

    // jump
    if(jumpIndex != std::string::npos) {
        *jump = _currentLine.substr(jumpIndex + 1);
    } else {
        *jump = "";
    }
}