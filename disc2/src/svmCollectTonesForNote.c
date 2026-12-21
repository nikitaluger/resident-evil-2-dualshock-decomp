/* identical to func_80084778 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_svmTn;
extern u8 g_svmCur[];

/**
 * Collects current program tones whose min/max note range contains the current SVM note, writing
 * matching tone indices and VAG indices to the output arrays and returning the match count.
 */
s32 svmCollectTonesForNote(s8 *toneIdxOut, s8 *vagIdxOut) {
    u8 matchCount;
    u8 toneIndex;
    u8 *toneAtr;
    u8 note;

    matchCount = 0;
    toneIndex = 0;
    if (g_svmCur[0] != 0) {
        do {
            toneAtr = (u8 *)((((g_svmCur[7] << 4) + toneIndex) << 5) + g_svmTn);
            note = g_svmCur[2];
            if (toneAtr[6] <= note && toneAtr[7] >= note) {
                vagIdxOut[matchCount] = *(u16 *)(toneAtr + 0x16);
                toneIdxOut[matchCount++] = toneIndex;
            }
            toneIndex++;
        } while (toneIndex < g_svmCur[0]);
    }
    return matchCount;
}
