#include "../header/Register.h"

Register::Register()
    : name(""), value(0)
{
}

Register::Register(const std::string& name, int value)
    : name(name), value(value)
{
}

void Register::setName(const std::string& name)
{
    this->name = name;
}

std::string Register::getName() const
{
    return name;
}

void Register::setValue(int value)
{
    this->value = value;
}

int Register::getValue() const
{
    return value;
}