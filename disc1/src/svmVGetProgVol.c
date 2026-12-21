s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 *gSvProgAtr;

/**
 * Selects a VAB program through svmVSetUp and returns that program's master
 * volume byte from the program attribute table, or -1 on failure.
 */
s32 svmVGetProgVol(s16 vabId, s16 progIndex) {
    s32 progVol;

    if (svmVSetUp(vabId, progIndex) == 0) {
        progVol = gSvProgAtr[progIndex * 0x10 + 1];
    } else {
        progVol = -1;
    }
    return progVol;
}
