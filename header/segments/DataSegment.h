#pragma once

#include "../Segment.h"
#include "../Variables.h"
#include "../Instruction.h"
#include "vector"

class DataSegment : public Segment {
private:
	Variables vars; 
public:
	DataSegment();
	void addData(const Variables& var);
	void setVariable(const std::string& name, int value);
    int getVariable(const std::string& name);
	void clear();
};