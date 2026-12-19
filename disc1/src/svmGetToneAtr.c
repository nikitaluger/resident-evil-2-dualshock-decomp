s32 svmVSetUp(s16 vabId, s16 prog);
extern s32 gSvVagAtr;
extern u8 gSvToneBank;
extern u8 gSvVabUsed[];

/**
 * Copies the attributes of one tone (a VagAtr entry) of the currently open VAB into
 * the caller's buffer. The entry is selected by tone bank * 16 + tone number; returns
 * 0 on success, or -1 when the VAB has not been opened.
 */
s32 svmGetToneAtr(s16 vabId, s16 prog, s32 tone, void *pAttr) {
    s32 toneOfs;
    u8 *pSrc;
    u8 *pDst;

    pDst = (u8 *)pAttr;
    if (gSvVabUsed[vabId] == 1) {
        svmVSetUp(vabId, prog);
        toneOfs = (s32)((tone + (gSvToneBank * 0x10)) << 0x10) >> 0xB;
        pDst[0] = *(u8 *)(toneOfs + gSvVagAtr + 0);
        pDst[1] = *(u8 *)(toneOfs + gSvVagAtr + 1);
        pDst[2] = *(u8 *)(toneOfs + gSvVagAtr + 2);
        pDst[3] = *(u8 *)(toneOfs + gSvVagAtr + 3);
        pDst[4] = *(u8 *)(toneOfs + gSvVagAtr + 4);
        pDst[5] = *(u8 *)(toneOfs + gSvVagAtr + 5);
        pDst[7] = *(u8 *)(toneOfs + gSvVagAtr + 7);
        pDst[6] = *(u8 *)(toneOfs + gSvVagAtr + 6);
        pDst[8] = *(u8 *)(toneOfs + gSvVagAtr + 8);
        pDst[9] = *(u8 *)(toneOfs + gSvVagAtr + 9);
        pDst[0xA] = *(u8 *)(toneOfs + gSvVagAtr + 0xA);
        pDst[0xB] = *(u8 *)(toneOfs + gSvVagAtr + 0xB);
        pDst[0xC] = *(u8 *)(toneOfs + gSvVagAtr + 0xC);
        pDst[0xD] = *(u8 *)(toneOfs + gSvVagAtr + 0xD);
        pSrc = (u8 *)(toneOfs + gSvVagAtr);
        *(u16 *)(pDst + 0x10) = *(u16 *)(pSrc + 0x10);
        *(u16 *)(pDst + 0x12) = *(u16 *)(pSrc + 0x12);
        *(u16 *)(pDst + 0x14) = *(u16 *)(pSrc + 0x14);
        *(u16 *)(pDst + 0x16) = *(u16 *)(pSrc + 0x16);
        return 0;
    }
    return -1;
}
