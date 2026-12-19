/* adapted from similar verified C in func_801932B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_80012FB8(s32, s32, s32, s32);

extern s32 D_800CFB2C;
extern s32 D_800CFB90;
extern u8 D_800CFBB8;
extern u8 *D_800CFDD0;
extern u8 D_801938A4;
extern char D_80190004[];
extern char D_80190010[];
extern char jtbl_8019001C[];
extern char D_80190028[];
extern char D_80190034[];
extern char D_80190040[];
extern char D_8019004C[];

void func_801932B0(void) {
    s32 idx;
    u8 *p;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 a3;

    idx = D_800CFBB8;
    if (((D_800CFB2C & 0x100) == 0) && ((D_800CFB90 & 0x10000000) != 0)) {
        p = D_800CFDD0;
        if (p[4] == 3) {
            D_801938A4 = 1;
            if ((p[8] & 4) != 0) {
                idx = 0xF;
            } else {
                idx = 0xE;
            }
        }
    }
    switch ((u8)idx) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        a0 = 0x93;
        a1 = 0x80198000;
        a3 = (s32)D_80190010;
        a2 = 1;
        break;
    case 14:
        a0 = 0x97;
        a1 = 0x80198000;
        a3 = (s32)jtbl_8019001C;
        a2 = 1;
        break;
    case 15:
        a0 = 0x98;
        a1 = 0x80198000;
        a3 = (s32)D_80190028;
        a2 = 1;
        break;
    case 12:
        a0 = 0x95;
        a1 = 0x80198000;
        a3 = (s32)D_80190034;
        a2 = 1;
        break;
    case 13:
        a0 = 0x96;
        a1 = 0x80198000;
        a3 = (s32)D_80190040;
        a2 = 1;
        break;
    case 11:
        a0 = 0x94;
        a1 = 0x80198000;
        a3 = (s32)D_8019004C;
        a2 = 1;
        break;
    case 0:
    default:
        a0 = 0x92;
        a1 = 0x80198000;
        a2 = 1;
        a3 = (s32)D_80190004;
        break;
    }
    func_80012FB8(a0, a1, a2, a3);
}
