#include <iostream>
#include "header/VirtualMachine.h"
#include "header/PlatformThread.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Использование: ./vm.exe <путь_к_файлу1> <путь_к_файлу2> ..." << std::endl;
        return 1;
    }

    unsigned coreCount = getHardwareConcurrency();
    if (coreCount == 0){
        coreCount = 1;
    }

    
    VirtualMachine vm(4);

    for (int i = 1; i < argc; ++i) {
        if (vm.addProgram(argv[i]) < 0)
            return 1;
    }

    vm.load();
    vm.run();

    return 0;
}


// g++ -std=c++17 -Iheader \
main.cpp \
src/ALU.cpp \
src/Core.cpp \
src/CPU.cpp \
src/FileHandler.cpp \
src/FlagRegister.cpp \
src/Instruction.cpp \
src/OperatingSystem.cpp \
src/Parser.cpp \
src/PlatformThread.cpp \
src/Program.cpp \
src/RAM.cpp \
src/Register.cpp \
src/Segment.cpp \
src/SegmentRegister.cpp \
src/Variables.cpp \
src/VirtualMachine.cpp \
src/analyzers/Lexer.cpp \
src/analyzers/SematicAnalyzer.cpp \
src/analyzers/SyntaxAnalyzer.cpp \
src/Segments/CodeSegment.cpp \
src/Segments/DataSegment.cpp \
src/Segments/StackSegment.cpp \
-o vm