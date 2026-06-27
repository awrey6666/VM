#include "../header/Instruction.h"
#include "vector"
#include "string"


Instruction::Instruction() : id(-1),  op(""), args({}) {};
Instruction::Instruction(int id, 
                        const std::string& operation,
                         const std::vector<std::string>& arguments)
                         : id(id), op(operation), args(arguments) {}

std::string Instruction::getOperation() const {
    return op;
}

std::vector<std::string> Instruction::getArguments() const {
    return args;
}