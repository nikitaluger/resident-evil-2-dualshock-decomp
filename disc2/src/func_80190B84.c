/* adapted from similar verified C in func_80190B84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_800769E0(s32 *, s32);
void func_80191B28(void);
void func_800599D8(s32, s32);
s32 func_80190D4C(u8, s32, s32, s32);
s32 func_80191688(s32);
extern s32 D_800CFB2C;
extern s32 D_800CFB90[];
extern s32 D_800D4670;
extern u8 D_80197018[];
extern u8 D_80197019;
extern u8 D_8019701B;
extern u8 D_8019701F;
extern u8 D_8019705A;

void func_80190B84(void) {
    u8 *p;
    s32 temp_a0;
    s32 var_a0;
    s32 *pf;

    p = D_80197018;
    temp_a0 = D_8019701B & 0xFF;
    switch (temp_a0) {
    case 0:
        D_8019705A = 0;
        D_8019701B += 1;
    case 1:
        if (p[7] < 2U) {
            if (func_80191688(0) != 0) {
                p[3] = p[3] + 1;
            }
        } else {
            if (func_80191688(1) != 0) {
                p[3] = p[3] + 1;
            }
        }
        break;
    case 2:
        switch (D_8019701F) {
        case 1:
            p[0] = 2;
            D_80197019 = 3;
            D_800CFB90[-25] |= 0x20000;
            break;
        case 0:
            p[0] = 2;
            D_80197019 = 2;
            break;
        case 2:
            p[0] = 7;
            break;
        case 3:
            D_800D4670 = 0;
            D_800CFB90[0] = 0;
            func_800769E0(&D_800CFB90[0], 0x1419);
            D_800CFB2C &= 0xFEFFFFFF;
            D_800CFB90[0] |= 0x80000000;
            func_800599D8(0x11, 0);
            func_80191B28();
            p[0] = 1;
            break;
        }
        break;
    }
    func_80190D4C(p[7], 3, 0, 0);
}
