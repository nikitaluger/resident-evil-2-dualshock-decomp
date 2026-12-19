/* identical to func_8006DCC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318();
s32 func_8008F8D0();
extern u8 D_800A9AD8[];
extern u8 D_800A9AD9[];
extern u8 D_800A9ADA[];
extern u8 D_800CE598[];
extern s32 D_800CFB90;
extern char D_800D48DC[];
extern u8 D_800D5BC2[];
extern u8 D_800D5BD1;
extern char D_800D6B78[];

void func_8006DC78(void) {
    void *sp;
    void *ot;
    u32 rem_cnt;
    u32 idx;
    u8 *p;

    ot = (void *) ((u8 *) D_800CE598 - 0x23E8 + (D_800CE598[0] << 5));
    sp = (void *) 0x8019C000;
    rem_cnt = 0xE;
    if (D_800CE598[0] != 0) {
        sp = (void *) 0x8019C014;
    }
    p = D_800CE598;
    do {
        rem_cnt--;
        if (D_800D5BD1 != 0) {
            *(u8 *) ((s8 *) sp + 4) = 0x80;
            *(u8 *) ((s8 *) sp + 5) = 0x80;
            *(u8 *) ((s8 *) sp + 6) = 0x80;
        } else {
            *(u8 *) ((s8 *) sp + 4) = 0x50;
            *(u8 *) ((s8 *) sp + 5) = 0x50;
            *(u8 *) ((s8 *) sp + 6) = 0x50;
        }
        if (func_80077318((s32) &D_800D48DC, (u32) D_800D5BC2[0]) != 0) {
            idx = rem_cnt * 8;
            if ((D_800A9AD9[idx] == D_800D5BC2[0]) && (func_80077318((s32) (D_800D48DC + 0x110), (u32) D_800A9AD8[idx]) == 0)) {
                if ((D_800CFB90 & 0x40000000) == 0) {
                    if ((D_800A9ADA[idx] & 0x40) == 0) {
                        func_8008F8D0(ot, sp);
                    }
                } else {
                    if (((s32) D_800CFB90 < 0) && ((D_800A9ADA[idx] & 0x40) != 0)) {
                        goto next_row;
                    }
                    if ((D_800A9ADA[idx] & 0x80) == 0) {
                        func_8008F8D0(ot, sp);
                    }
                }
            }
        }
next_row:
        sp += 0x28;
    } while (rem_cnt != 0);
    func_8008F8D0(ot, p[0] * 0xC + D_800D6B78);
}
