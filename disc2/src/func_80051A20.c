/* identical to func_80051A48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *volatile D_800CE2E8;

u32 func_80051A20(void *pAot) {
    u8 *pEm;
    s16 *pDat;

    pDat = (s16 *)pAot;
    pEm = D_800CE2E8;
    *(s32 *)(pEm + 0x38) += pDat[0];
    *(s32 *)(pEm + 0x3C) += pDat[1];
    *(s32 *)(pEm + 0x40) += pDat[2];
    *(s32 *)(D_800CE2E8 + 0) |= 0x20000;
    return 0;
}
