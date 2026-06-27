#include "../header/ALU.h"

ALU::ALU() {}

ALU::~ALU() {}

int ALU::add_(int a, int b) {
    return a + b;
}

int ALU::sub_(int a, int b) {
    return a - b;
}

int ALU::mul_(int a, int b) {
    return a * b;
}

int ALU::div_(int a, int b) {
    return a / b;
}

int ALU::mod_(int a, int b) {
    return a % b;
}

int ALU::inc_(int a) {
    return a + 1;
}

int ALU::dec_(int a) {
    return a - 1;
}

int ALU::and_(int a, int b) {
    return a & b;
}

int ALU::or_(int a, int b) {
    return a | b;
}

int ALU::xor_(int a, int b) {
    return a ^ b;
}

int ALU::not_(int a) {
    return ~a;
}

void ALU::cmp_(int a, int b)
{
    int result = a - b;

    flagregister.set_zero_flag(result == 0);
    flagregister.set_sign_flag(result < 0);
}


bool ALU::jmp_() {
    return true;
}

bool ALU::je_() {
    return flagregister.get_zero_flag();
}

bool ALU::jne_() {
    return !flagregister.get_zero_flag();
}

bool ALU::jl_() {
    return flagregister.get_sign_flag();
}

bool ALU::jle_() {
    return flagregister.get_zero_flag() ||
           flagregister.get_sign_flag();
}

bool ALU::jg_() {
    return !flagregister.get_zero_flag() &&
           !flagregister.get_sign_flag();
}

bool ALU::jge_() {
    return !flagregister.get_sign_flag();
}