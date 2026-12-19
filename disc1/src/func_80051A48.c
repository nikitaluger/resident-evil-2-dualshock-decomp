extern u8 *volatile D_800CE330;

u32 func_80051A48(void *pAot) {
    u8 *pEm;
    s16 *pDat;

    pDat = (s16 *)pAot;
    pEm = D_800CE330;
    *(s32 *)(pEm + 0x38) += pDat[0];
    *(s32 *)(pEm + 0x3C) += pDat[1];
    *(s32 *)(pEm + 0x40) += pDat[2];
    *(s32 *)(D_800CE330 + 0) |= 0x20000;
    return 0;
}
