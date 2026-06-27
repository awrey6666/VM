#include "../header/FlagRegister.h"

void FlagRegister::set_zero_flag(bool arg) {
    zero_flag = arg;
}

void FlagRegister::set_sign_flag(bool arg) {
    sign_flag = arg;
}

bool FlagRegister::get_zero_flag() {
    return zero_flag;
}

bool FlagRegister::get_sign_flag() {
    return sign_flag;
}