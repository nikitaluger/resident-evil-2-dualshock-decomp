/* identical to func_800845E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s16 D_800DCBFE;
extern u32 D_800EA208[];

s16 func_800845A0(s16 arg0, u16 *arg1, u16 *arg2) {
    u8 *p;
    s16 *g;

    p = (u8 *)D_800EA208[(u8)arg0];
    do { g = &D_800DCBFE; } while (0);
    *g = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    *arg1 = *(u16 *)(p + 0x58);
    *arg2 = *(u16 *)(p + 0x5A);
    return *g;
}
