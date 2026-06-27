#pragma once
#include "FlagRegister.h"

class ALU {
private:
    FlagRegister flagregister; 

public:
    ALU();
    ~ALU();
    
    FlagRegister& getFlagRegister() { return flagregister; }

    int add_(int a, int b);
    int sub_(int a, int b);
    int mul_(int a, int b);
    int div_(int a, int b);
    int mod_(int a, int b);

    int inc_(int a);
    int dec_(int a);

    int and_(int a, int b);
    int or_(int a, int b);
    int xor_(int a, int b);
    int not_(int a);

    void cmp_(int a, int b);

    bool jmp_();
    bool je_();
    bool jne_();
    bool jl_();
    bool jle_();
    bool jg_();
    bool jge_();

};