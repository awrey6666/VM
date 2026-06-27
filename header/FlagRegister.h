

class FlagRegister{
private:
    bool zero_flag = false;
    bool sign_flag = false;
public:
    void set_zero_flag(bool arg);
    void set_sign_flag(bool arg);

    bool get_zero_flag();
    bool get_sign_flag();
};
