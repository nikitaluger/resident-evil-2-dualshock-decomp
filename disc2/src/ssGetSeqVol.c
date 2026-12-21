/* identical to func_800845E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s16 g_svmSeqSepNo;
extern u32 gSeqTrackWork[];

s16 ssGetSeqVol(s16 arg0, u16 *arg1, u16 *arg2) {
    u8 *p;
    s16 *g;

    p = (u8 *)gSeqTrackWork[(u8)arg0];
    do { g = &g_svmSeqSepNo; } while (0);
    *g = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    *arg1 = *(u16 *)(p + 0x58);
    *arg2 = *(u16 *)(p + 0x5A);
    return *g;
}
