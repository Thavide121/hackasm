#include<unordered_map>
#include<iostream>

#ifndef SYMBOL_TABLE
#define SYMBOL_TABLE
class SymbolTable {
    private:
        std::unordered_map<std::string, int> symbolTable;
    public:
        SymbolTable();
        void addEntry(const std::string& symbol, int address);
        bool contains(const std::string& symbol);
        int getAddress(const std::string& symbol);
};
#endif