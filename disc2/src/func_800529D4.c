/* identical to func_800529FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_800D4890;
extern s8 D_800D4B5C;
s32 func_80085E58(s32 arg0);
s32 func_80015FE8(void);

void func_800529D4(void) {
    s32 Cnt;
    s32 temp_v1;
    u32 Bit;
    u32 Hit;
    u32 Mask;

    temp_v1 = func_80085E58(-1);
    Cnt = temp_v1 % 512;
    while (Cnt-- != 0) {
        func_80015FE8();
    }
    Mask = 0;
    Hit = 0;
    Bit = 0;
    do {
        if ((func_80015FE8() & 1) != 0) {
            Hit++;
            Mask |= 1 << Bit;
            if (Hit == 4) {
                break;
            }
        }
        Bit++;
        if (Bit - Hit >= 4) {
            Mask |= 0xF0 << Hit;
            break;
        }
    } while (Bit < 8);
    D_800D4890 = Mask;
    D_800D4B5C = ~Mask;
}
