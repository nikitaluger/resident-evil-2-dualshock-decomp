/* identical to func_800527B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 func_8002C83C(s32 *, void *);
extern s32 func_8002C920(s32 *, void *);
extern u8 D_800D41E8[];

s16 func_8005278C(s32 arg0, s32 arg1) {
    s32 sp10[4];
    u16 sp20[16];
    u32 i;
    u8 n;
    void **p;
    u8 *e;

    sp10[0] = arg0;
    sp10[1] = 0;
    sp10[2] = arg1;
    n = D_800D41E8[0];
    i = 0;
    if (n != 0) {
        p = (void **) ((u8 *) D_800D41E8 - 0x5CD8);
        do {
            e = (u8 *) *p;
            p++;
            if (e == NULL) {
                continue;
            }
            do { i++; } while (0);
            if (e[0] != 7) {
                continue;
            }
            if (e[1] & 0x80) {
                sp20[2] = *(u16 *) (e + 4);
                sp20[3] = *(u16 *) (e + 6);
                sp20[4] = *(u16 *) (e + 8);
                sp20[5] = *(u16 *) (e + 0xA);
                sp20[6] = *(u16 *) (e + 0xC);
                sp20[7] = *(u16 *) (e + 0xE);
                sp20[8] = *(u16 *) (e + 0x10);
                sp20[9] = *(u16 *) (e + 0x12);
                if (func_8002C83C(sp10, sp20) != 0) {
                    return *(s16 *) (e + 0x14);
                }
            } else {
                if (func_8002C920(sp10, e + 4) != 0) {
                    return *(s16 *) (e + 0xC);
                }
            }
        } while (i < n);
    }
    return 0;
}
