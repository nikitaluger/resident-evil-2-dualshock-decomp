/* identical to func_80086A90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800ACCC4;
extern s32 D_800ACCC8[];

s32 func_80086A48(s32 arg0, s32 arg1) {
    s32 old = D_800ACCC8[arg0];
    if (arg1 != old) {
        if (arg1 != 0) {
            D_800ACCC8[arg0] = arg1;
            *D_800ACCC4 = (*D_800ACCC4 & 0xFFFFFF) | 0x800000 | (1 << (arg0 + 0x10));
        } else {
            D_800ACCC8[arg0] = 0;
            *D_800ACCC4 = ((*D_800ACCC4 & 0xFFFFFF) | 0x800000) & ~(1 << (arg0 + 0x10));
        }
    }
    return old;
}
