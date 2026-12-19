struct DslATV {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
};
void func_80013A7C(s32 arg0);
void func_80084E6C(void);
void func_80084E80(void);
void func_8008BEBC(struct DslATV *arg0);

void setSoundOutputMode(u8 sorm) {
    struct DslATV volume[2];

    if ((sorm & 1) != 0) {
        func_80013A7C(0);
        func_80084E6C();
        volume[0].val0 = 63;
        volume[0].val1 = 63;
        volume[0].val2 = 63;
        volume[0].val3 = 63;
    } else {
        func_80013A7C(1);
        func_80084E80();
        volume[0].val0 = 127;
        volume[0].val1 = 0;
        volume[0].val2 = 127;
        volume[0].val3 = 0;
    }
    func_8008BEBC(volume);
}
