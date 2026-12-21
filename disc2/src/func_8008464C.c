/* identical to playVoiceById in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s16 g_svmSeqSepNo;
extern u32 gSeqTrackWork[];

s16 func_8008464C(s16 arg0) {
    u8 *p;

    p = (u8 *)gSeqTrackWork[arg0 & 0xFF];
    g_svmSeqSepNo = arg0;
    p += ((arg0 & 0xFF00) >> 8) * 0xB0;
    return *(s16 *)(p + 0x5A);
}
