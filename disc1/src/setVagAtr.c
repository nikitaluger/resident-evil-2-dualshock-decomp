s32 svmVSetUp(s16 arg0, s16 arg1);
extern s32 gSvVagAtr;
extern u8 gSvToneBank;
extern u8 gSvVabUsed[];

/**
 * Copies one 0x18-byte VAG attribute record from pAtr into the VAG table
 * entry for the given VAB, program and tone, first selecting that VAB and
 * program with svmVSetUp. Returns 0 on success, or -1 when the VAB is not
 * loaded.
 */
s32 setVagAtr(s16 vabId, s16 program, s32 tone, void *pAtr) {
    s32 atrOffset;
    u8 *pSrc;
    u8 *pDst;

    pSrc = (u8 *)pAtr;
    if (gSvVabUsed[vabId] == 1) {
        svmVSetUp(vabId, program);
        atrOffset = (s32)((tone + (gSvToneBank * 0x10)) << 0x10) >> 0xB;
        *(u8 *)(atrOffset + gSvVagAtr + 0) = pSrc[0];
        *(u8 *)(atrOffset + gSvVagAtr + 1) = pSrc[1];
        *(u8 *)(atrOffset + gSvVagAtr + 2) = pSrc[2];
        *(u8 *)(atrOffset + gSvVagAtr + 3) = pSrc[3];
        *(u8 *)(atrOffset + gSvVagAtr + 4) = pSrc[4];
        *(u8 *)(atrOffset + gSvVagAtr + 5) = pSrc[5];
        *(u8 *)(atrOffset + gSvVagAtr + 7) = pSrc[7];
        *(u8 *)(atrOffset + gSvVagAtr + 6) = pSrc[6];
        *(u8 *)(atrOffset + gSvVagAtr + 8) = pSrc[8];
        *(u8 *)(atrOffset + gSvVagAtr + 9) = pSrc[9];
        *(u8 *)(atrOffset + gSvVagAtr + 0xA) = pSrc[0xA];
        *(u8 *)(atrOffset + gSvVagAtr + 0xB) = pSrc[0xB];
        *(u8 *)(atrOffset + gSvVagAtr + 0xC) = pSrc[0xC];
        *(u8 *)(atrOffset + gSvVagAtr + 0xD) = pSrc[0xD];
        pDst = (u8 *)(atrOffset + gSvVagAtr);
        *(u16 *)(pDst + 0x10) = *(u16 *)(pSrc + 0x10);
        *(u16 *)(pDst + 0x12) = *(u16 *)(pSrc + 0x12);
        *(u16 *)(pDst + 0x14) = *(u16 *)(pSrc + 0x14);
        *(u16 *)(pDst + 0x16) = *(u16 *)(pSrc + 0x16);
        return 0;
    }
    return -1;
}
