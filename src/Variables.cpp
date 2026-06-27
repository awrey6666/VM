#include "../header/Variables.h"

void Variables::setVariable(const std::string& name, int value) {
    variables[name] = value;
}

int Variables::getVariable(const std::string& name) const {
    auto it = variables.find(name);
    if (it == variables.end())
        return 0;
    return it->second;
}

bool Variables::hasVariable(const std::string& name) const {
    return variables.count(name) > 0;
}

void Variables::deleteVariable(const std::string& name) {
    variables.erase(name);
}

void Variables::clear() {
    variables.clear();
}

const std::unordered_map<std::string, int>& Variables::getAll() const {
    return variables;
}
