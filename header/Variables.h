#pragma once

#include <unordered_map>
#include <string>

class Variables {
private:
    std::unordered_map<std::string, int> variables;

public:
    void setVariable(const std::string& name, int value);
    int getVariable(const std::string& name) const;
    bool hasVariable(const std::string& name) const;
    void deleteVariable(const std::string& name);
    void clear();
    const std::unordered_map<std::string, int>& getAll() const;
};
