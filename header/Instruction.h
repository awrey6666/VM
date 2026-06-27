#pragma once


#include "vector"
#include "string"

struct Instruction {
    int id;
    std::string op;
    std::vector<std::string> args;
public:
	Instruction();
	Instruction(int id, const std::string& operation, const std::vector<std::string>& arguments);
    std::string getOperation() const;
    std::vector<std::string> getArguments() const;
};