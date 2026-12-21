extern s32 D_800D5228[];
extern s32 D_800D5270[];
extern s32 D_800D52B8[];
extern s16 D_800D7664;
extern s32 gSvProgAtr;
extern s32 gSvVabHdr;
extern s32 gSvVagAtr;
extern s8 gSvCurVabId;
extern s8 D_800DCC36;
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
        if ((s16)prog < D_800D7664) {
            goto repair_exit;
        }
    }
    return -1;
repair_exit:
    vabHdr = D_800D5270[vabId];
            progAtr = D_800D5228[vabId];
            gSvCurVabId = vabIdByte;
            vagAtr = D_800D52B8[vabId];
            (&gSvToneBank)[-1] = progByte;
            gSvToneBank = *(s32 *)(((s16)prog << 4) + progAtr + 8);
            gSvVabHdr = vabHdr;
            gSvProgAtr = progAtr;
            gSvVagAtr = vagAtr;
            return 0;
}
