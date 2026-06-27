#pragma once

#include <string>


class Register {
private:
    std::string name;
    int value; 
public:
    Register();
    Register(const std::string& name, int value = 0);

    void setName(const std::string& name);
    std::string getName() const;

    void setValue(int value);
    int getValue() const;
};