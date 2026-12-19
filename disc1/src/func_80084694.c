extern s16 D_800DCC46;
extern u32 gSeqChannels[];

s16 func_80084694(s16 arg0) {
    u8 *p;

    p = (u8 *)gSeqChannels[arg0 & 0xFF];
    D_800DCC46 = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    return *(s16 *)(p + 0x5A);
}
