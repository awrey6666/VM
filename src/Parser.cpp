#include "../header/Parser.h"


Parser::Parser() {}
std::string Parser::delete_probels(const std::string& str){
	std::string result;
	for (int i = 0; i < str.size(); i++) {
	    if (str[i] != ' ' || (i > 0 && str[i - 1] != ' ')) {
	        result += str[i];
	    }
	}
	return result;
}

Program Parser::parse(const std::vector<std::vector<std::string>>& tokens) {
    Program parsedProgram;

    for (int i = 0; i < tokens.size(); i++) {
        const std::vector<std::string>& lineTokens = tokens[i];
        if (lineTokens.empty()) continue;

        std::string operation = lineTokens[0];
        std::vector<std::string> arguments(lineTokens.begin() + 1, lineTokens.end());

        Instruction instruction(i, operation, arguments);
        parsedProgram.getInstructions().push_back(instruction);
    }

    return parsedProgram;
}