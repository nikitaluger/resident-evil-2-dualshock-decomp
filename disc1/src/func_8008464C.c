/* adapted from similar verified C in func_80084694 (matched), with its names changed by decompdecomp */
extern s16 D_800DCC46;
extern u32 gSeqChannels[];

s16 func_8008464C(s16 arg0) {
    u8 *p;

    p = (u8 *)gSeqChannels[arg0 & 0xFF];
    D_800DCC46 = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    return *(s16 *)(p + 0x58);
}
