extern s32 gSvVabProgAtr[];
extern s32 gSvVabHdrTable[];
extern s32 gSvVagAtrTable[];
extern s16 gSvMaxPrograms;
extern s32 gSvProgAtr;
extern s32 gSvVabHdr;
extern s32 gSvVagAtr;
extern s8 gSvCurVabId;
extern s8 gSvCurrentProg;
extern s8 gSvToneBank;
extern u8 gSvVabUsed[];

/**
 * Selects a VAB program for subsequent SVM voice operations. Validates the VAB id and program index,
 * caches the current VAB/prog/tone pointers and current VAB/program ids, and returns 0 on success or
 * -1 on invalid input.
 */
s32 svmVSetUp(s32 vabId, s16 prog) {
    s32 vabHdr;
    s32 progAtr;
    s32 vagAtr;
    s8 vabIdByte;
    s8 progByte;

    vabIdByte = vabId;
    progByte = prog;
    if ((u32)(vabId & 0xFFFF) < 0x10) {
        vabId = (s16)vabId;
        if (gSvVabUsed[vabId] != 1) {
            return -1;
        }
        if ((s16)prog < gSvMaxPrograms) {
            goto repair_exit;
        }
    }
    return -1;
repair_exit:
    vabHdr = gSvVabHdrTable[vabId];
            progAtr = gSvVabProgAtr[vabId];
            gSvCurVabId = vabIdByte;
            vagAtr = gSvVagAtrTable[vabId];
            (&gSvToneBank)[-1] = progByte;
            gSvToneBank = *(s32 *)(((s16)prog << 4) + progAtr + 8);
            gSvVabHdr = vabHdr;
            gSvProgAtr = progAtr;
            gSvVagAtr = vagAtr;
            return 0;
}
