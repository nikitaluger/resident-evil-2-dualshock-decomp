/* identical to func_8008464C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80084694 (matched), with its names changed by decompdecomp */
extern s16 D_800DCBFE;
extern u32 D_800EA208[];

s16 func_80084604(s16 arg0) {
    u8 *p;

    p = (u8 *)D_800EA208[arg0 & 0xFF];
    D_800DCBFE = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    return *(s16 *)(p + 0x58);
}
