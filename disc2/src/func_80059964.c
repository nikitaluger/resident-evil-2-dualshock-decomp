/* identical to func_8005998C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct DslATV {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
};
void func_80013A7C(s32 arg0);
void func_80084E24(void);
void func_80084E38(void);
void func_8008BE74(struct DslATV *arg0);

void func_80059964(u8 sorm) {
    struct DslATV volume[2];

    if ((sorm & 1) != 0) {
        func_80013A7C(0);
        func_80084E24();
        volume[0].val0 = 63;
        volume[0].val1 = 63;
        volume[0].val2 = 63;
        volume[0].val3 = 63;
    } else {
        func_80013A7C(1);
        func_80084E38();
        volume[0].val0 = 127;
        volume[0].val1 = 0;
        volume[0].val2 = 127;
        volume[0].val3 = 0;
    }
    func_8008BE74(volume);
}
