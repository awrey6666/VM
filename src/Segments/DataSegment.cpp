#include "../../header/segments/DataSegment.h"
#include "../../header/Variables.h"
#include "../../header/Segment.h"
#include "vector"

DataSegment::DataSegment() : Segment("data") {}

void DataSegment::setVariable(const std::string& name, int value) {
    vars.setVariable(name, value);
}
void DataSegment::addData(const Variables& var) {
    vars = var;
}
int DataSegment::getVariable(const std::string& name) {
    return vars.getVariable(name);
}
void DataSegment::clear() {
	vars.clear();
}