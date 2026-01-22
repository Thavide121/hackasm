#include "op_code_table.h"
#include <unordered_map>
#include <iostream>

std::string OpCodeTable::dest(const std::string& mnemonic) {
    if(mnemonic.empty()) {
        return "000";
    }

    if(mnemonic.length() > 3) {
        throw std::runtime_error("Dest not valid");
    }
    
    bool A = false;
    bool M = false;
    bool D = false;
    for(int i = 0; i < mnemonic.length(); i++) {
        switch (mnemonic[i])
        {
        case 'A':
            A = true;
            break;
        case 'M':
            M = true;
            break;
        case 'D':
            D = true;
            break;
        default:
            throw std::runtime_error("\"" + mnemonic + "\" is not a valid dest");
            break;
        }
    }

    return std::string(A ? "1" : "0") + (D ? "1" : "0") + (M ? "1" : "0");
}



static const std::unordered_map<std::string, std::string> jumpTable = {
    {"", "000"},
    {"JGT", "001"},
    {"JEQ", "010"},
    {"JGE", "011"},
    {"JLT", "100"},
    {"JNE", "101"},
    {"JLE", "110"},
    {"JMP", "111"},
};

std::string OpCodeTable::jump(const std::string& mnemonic) {
    auto it = jumpTable.find(mnemonic);
    if (it != jumpTable.end()) {
        return it->second;
    }
    throw std::runtime_error("\"" + mnemonic + "\" is not a valid jump");
}



static const std::unordered_map<std::string, std::string> compTable = {
    {"0","0101010"},
    {"1","0111111"},
    {"-1","0111010"},
    {"D","0001100"},
    {"A","0110000"},
    {"!D","0001101"},
    {"!A","0110001"},
    {"-D","0001111"},
    {"-A","0110011"},
    {"D+1","0011111"}, {"1+D","0011111"},
    {"A+1","0110111"}, {"1+A","0110111"},
    {"D-1","0001110"},
    {"A-1","0110010"},
    {"D+A","0000010"}, {"A+D","0000010"},
    {"D-A","0010011"},
    {"A-D","0000111"},
    {"D&A","0000000"}, {"A&D","0000000"},
    {"D|A","0010101"}, {"A|D","0010101"},
    {"M","1110000"},
    {"!M","1110001"},
    {"-M","1110011"},
    {"M+1","1110111"}, {"1+M","1110111"},
    {"M-1","1110010"},
    {"D+M","1000010"}, {"M+D","1000010"},
    {"D-M","1010011"},
    {"M-D","1000111"},
    {"D&M","1000000"}, {"M&D","1000000"},
    {"D|M","1010101"}, {"M|D","1010101"},
};

std::string OpCodeTable::comp(const std::string& mnemonic) {
    auto it = compTable.find(mnemonic);
    if (it != compTable.end()) {
        return it->second;
    }
    throw std::runtime_error("\"" + mnemonic + "\" is not a valid comp");
}