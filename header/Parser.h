#pragma once

#include "FileHandler.h"
#include "analyzers/Lexer.h"
#include "analyzers/SyntaxAnalyzer.h"
#include "analyzers/SematicAnalyzer.h"
#include "Program.h"
#include "vector"
#include "string"

class Parser {
private:
	FileHandler fileHandler;
	Lexer lexer;
	SyntaxAnalyzer syntaxAnalyzer;
	SematicAnalyzer sematicAnalyzer;
public:
	Parser();
	std::string delete_probels(const std::string& str);
	Program parse(const std::vector<std::vector<std::string>>& tokens);
}; 