#include<iostream>

#ifndef OP_CODE_TABLE
#define OP_CODE_TABLE
class OpCodeTable {
    public:
        std::string dest(const std::string& mnemonic);
        std::string comp(const std::string& mnemonic);
        std::string jump(const std::string& mnemonic);
};
#endif