#include <iostream>
#include "parser.h"
#include "writer.h"
#include "op_code_table.h"
#include "symbol_table.h"
#include "command_type.h"
#include "log.h"
using namespace std;


int main(int argc, char* argv[]) {
    // controllo parametri
    if(argc < 2) {
        cerr << "Uso: hackasm <input> [-o output] [-dbg]\n";
        return 1;
    }

    string inputFile = argv[1];
    string outputFile = "output";
    bool debugFile = false;

    // cerca -o tra gli argomenti
    for(int i = 2; i < argc; ++i) {
        string arg = argv[i];
        if(arg == "-o" && i+1 < argc) {
            outputFile = argv[i+1];
            i++;
        }
        if(arg == "-dbg") {
            debugFile = true;
        }
    }

    Parser parser(inputFile+".asm");
    Writer writer(outputFile+".hack", !debugFile ? "" : outputFile+".dbg");
    OpCodeTable opCodeTable;
    SymbolTable symbolTable;

    try {
        int running_number = 0;
        parser.advance();
        if(!parser.hasMoreCommands()) {
            cout << "Input file empty";
            return 0;
        }

        // first pass
        do {
            if(parser.lineEmpty()) {
                parser.advance();
                continue;
            }

            CommandType commandType = parser.commandType();
            if(commandType == CommandType::A || commandType == CommandType::C) {
                writer.writeDbg(running_number, parser.currentLineIndex()-1);
                running_number++;
            } else {
                std::string symbol = parser.symbol();
                if(symbolTable.contains(symbol)) {
                    warning(symbol+" is being redefined", parser.currentLineIndex());
                }
                symbolTable.addEntry(symbol, running_number);
            }
            parser.advance();
        } while(parser.hasMoreCommands());

        running_number = 16;
        parser.reset();
        parser.advance();

        // second pass
        do {
            if(parser.lineEmpty()) {
                parser.advance();
                continue;
            }

            CommandType commandType = parser.commandType();
            if(commandType == CommandType::A) {
                string symbol = parser.symbol();
                if(parser.isNumeric(symbol)) {
                    int value = std::stoi(symbol);
                    writer.writeACommand(value);
                } else {
                    if(symbolTable.contains(symbol)) {
                        int value = symbolTable.getAddress(symbol);
                        writer.writeACommand(value);
                    } else {
                        writer.writeACommand(running_number);
                        symbolTable.addEntry(symbol, running_number);
                        running_number++;
                    }
                }
            } else if(commandType == CommandType::C) {
                string dest, comp, jump;
                parser.parse_c(&dest, &comp, &jump);
                writer.writeCCommand(opCodeTable.dest(dest), opCodeTable.jump(jump), opCodeTable.comp(comp));
            }

            parser.advance();
        } while(parser.hasMoreCommands());

        success("Program assembled successfully into "+outputFile+".hack");
    } catch(const std::exception& e) {
        error(e.what(), parser.currentLineIndex());
        return 1;
    }

    return 0;
}