#include <fstream>

#ifndef WRITER
#define WRITER
class Writer {
    private:
        std::ofstream out;
        std::ofstream outDbg;
    public:
        Writer(const std::string& fileName, const std::string& dbgFileName);
        void writeDbg(int PC, int line);
        void writeACommand(int value);
        void writeCCommand(const std::string& dest, const std::string& jump, const std::string& comp);
};
#endif