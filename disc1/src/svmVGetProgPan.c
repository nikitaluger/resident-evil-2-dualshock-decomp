s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 *gSvProgAtr;

/**
 * Selects a VAB program through svmVSetUp and returns that program's pan byte
 * from the program attribute table, or -1 on failure.
 */
s32 svmVGetProgPan(s16 vabId, s16 progIndex) {
    s32 progPan;

    if (svmVSetUp(vabId, progIndex) == 0) {
        progPan = gSvProgAtr[progIndex * 0x10 + 4];
    } else {
        progPan = -1;
    }
    return progPan;
}
