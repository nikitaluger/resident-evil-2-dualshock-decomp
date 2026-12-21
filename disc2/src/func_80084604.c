/* identical to func_8008464C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in playVoiceById (matched), with its names changed by decompdecomp */
extern s16 g_svmSeqSepNo;
extern u32 gSeqTrackWork[];

s16 func_80084604(s16 arg0) {
    u8 *p;

    p = (u8 *)gSeqTrackWork[arg0 & 0xFF];
    g_svmSeqSepNo = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    return *(s16 *)(p + 0x58);
}
