extern s8 D_800D48D8;
extern s8 D_800D4BA4;
s32 func_80085EA0(s32 arg0);
s32 Rnd(void);

void func_800529FC(void) {
    s32 Cnt;
    s32 temp_v1;
    u32 Bit;
    u32 Hit;
    u32 Mask;

    temp_v1 = func_80085EA0(-1);
    Cnt = temp_v1 % 512;
    while (Cnt-- != 0) {
        Rnd();
    }
    Mask = 0;
    Hit = 0;
    Bit = 0;
    do {
        if ((Rnd() & 1) != 0) {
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
    D_800D48D8 = Mask;
    D_800D4BA4 = ~Mask;
}
