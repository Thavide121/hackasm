#include "symbol_table.h"
#include<unordered_map>
#include<iostream>

SymbolTable::SymbolTable() {
    symbolTable = {
        {"SP", 0},
        {"LCL", 1},
        {"ARG", 2},
        {"THIS", 3},
        {"THAT", 4},
        {"R0", 0},
        {"R1", 1},
        {"R2", 2},
        {"R3", 3},
        {"R4", 4},
        {"R5", 5},
        {"R6", 6},
        {"R7", 7},
        {"R8", 8},
        {"R9", 9},
        {"R10", 10},
        {"R11", 11},
        {"R12", 12},
        {"R13", 13},
        {"R14", 14},
        {"R15", 15},
        {"STDOUT", 16383},
        {"SCREEN", 16384},
        {"KBD", 24576},
    };
}

void SymbolTable::addEntry(const std::string& symbol, int address) {
    symbolTable[symbol] = address;
}

bool SymbolTable::contains(const std::string& symbol) {
    auto it = symbolTable.find(symbol);
    return it != symbolTable.end();
}

int SymbolTable::getAddress(const std::string& symbol) {
    auto it = symbolTable.find(symbol);
    if (it != symbolTable.end()) {
        return it->second;
    }
    return -1;
}
