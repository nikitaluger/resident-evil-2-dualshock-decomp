/* identical to func_80051B04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D4454;
extern u8 D_800D4202;
s32 func_8002FE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800696CC(s32 arg0);
extern u8 D_800CC1A0[];
extern s32 D_800CFB2C;
extern s32 D_800CFB94;
extern s8 D_800DF300;
extern s32 D_800DF344;
extern u8 D_800E86F4;

void func_80051ADC(void) {
    u8 *base;
    s32 state;

    base = D_800CC1A0;
    state = D_800D4202;
    switch (state) {
    case 0:
        if (func_800696CC(0x1E) >= 0) {
            func_8002FE54(0, 0x100, 1, 0xFF000000);
            D_800D4202 = 1;
            return;
        }
        D_800CFB94 = D_800DF344;
        func_8002FE54(0, 0x100, 0, 0xFF000000);
        D_800D4454 = 0;
        D_800D4202 = 0;
        return;
    case 1:
        if ((D_800E86F4 & 0x80) == 0) {
            if ((D_800E86F4 & 1) == 0) {
                D_800DF300 = 1;
                D_800CFB2C |= 0x40000;
            } else {
                D_800CFB94 = D_800DF344;
            }
            *(s32 *)(base + 0x82B4) = 0;
            *(u8 *)(base + 0x8062) = 0;
        }
        break;
    }
}
