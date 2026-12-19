extern s16 D_800DCC46;
extern u32 gSeqChannels[];

s16 SsVmGetSeqVol(s16 arg0, u16 *arg1, u16 *arg2) {
    u8 *p;
    s16 *g;

    p = (u8 *)gSeqChannels[(u8)arg0];
    do { g = &D_800DCC46; } while (0);
    *g = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    *arg1 = *(u16 *)(p + 0x58);
    *arg2 = *(u16 *)(p + 0x5A);
    return *g;
}
