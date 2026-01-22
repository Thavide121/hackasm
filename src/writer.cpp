#include "writer.h"
#include <bitset>

std::string to15Bit(int value) {
    return std::bitset<15>(value).to_string();
}



Writer::Writer(const std::string& fileName, const std::string& dbgFileName) : out(fileName), outDbg(dbgFileName) {
    if (!out) {
        throw std::runtime_error("Error opening file" + fileName);
    }
};

void Writer::writeDbg(int PC, int line) {
    if(!outDbg) return;
    outDbg << PC << " " << line << "\n";
}


void Writer::writeACommand(int value) {
    if (value < 0 || value > 32767) {
        throw std::runtime_error("Value out of range");
    }

    out << "0" << to15Bit(value) << "\n";
}

void Writer::writeCCommand(const std::string& dest, const std::string& jump, const std::string& comp) {
    out << "111" << comp << dest << jump << "\n";
}