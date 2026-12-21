/* identical to func_80081CEC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char g_svmVoiceEnv[];
extern char g_svmSregAddr[];
extern char g_svmSregAdsr1[];
extern char g_svmSregAdsr2[];
extern u8 g_svmVoiceRegDirty[];
extern s32 g_svmEnvxHist[];
extern s32 *g_svmPg;
extern s32 *g_svmTn;
extern u16 g_svmAdsr2Bias;
extern u8 g_svmToneBase;
extern u8 g_svmTone;
extern u16 g_svmToneVagIdx;
extern s16 gSvmVoiceNo;
extern s16 g_svmVoiceOffset[];
extern s16 g_svmToneIndex;

/**
 * Allocates the SPU voice gSvmVoiceNo for the current tone: sets the voice's register offset and tone
 * index, clears its bit from the envelope idle history, fills the start-address and ADSR shadows from
 * the program and tone tables, and marks those registers dirty for the next svmUpdateVoices flush.
 */
void svmDoAllocate(void) {
    s32 *pTone;
    u8 __repair_frame[8];
    s32 i;
    s32 *pMask;
    s16 *pVoiceOfs;

    i = 0;
    pVoiceOfs = &g_svmVoiceOffset[0]; { }
    *pVoiceOfs = gSvmVoiceNo * 8;
    g_svmToneIndex = g_svmTone + g_svmToneBase * 0x10;
    *(u16 *)(g_svmVoiceEnv + gSvmVoiceNo * 0x36) = 0x7FFF;
    { for (; i < 16; i++) {
        *(g_svmEnvxHist + i) &= ~(1 << *((&g_svmVoiceOffset[0]) - 1));
    } }
    if ((s16)(g_svmToneVagIdx & 1) > 0) {
        *(u16 *)(g_svmSregAddr + g_svmVoiceOffset[0] * 2) = *(u16 *)((char *)g_svmPg + ((((s16)g_svmToneVagIdx - 1) / 2) * 0x10) + 0xC);
        g_svmVoiceRegDirty[gSvmVoiceNo] |= 8;
    } else {
        *(u16 *)(g_svmSregAddr + g_svmVoiceOffset[0] * 2) = *(u16 *)((char *)g_svmPg + ((((s16)g_svmToneVagIdx - 1) / 2) * 0x10) + 0xE);
        g_svmVoiceRegDirty[gSvmVoiceNo] |= 8;
    }
    pTone = g_svmTn;
    *(u16 *)(g_svmSregAdsr1 + *(&g_svmVoiceOffset[0]) * 2) = *(u16 *)((char *)pTone + (((g_svmToneBase * 0x10) + g_svmTone) * 32) + 0x10);
    *(u16 *)(g_svmSregAdsr2 + *(&g_svmVoiceOffset[0]) * 2) = *(u16 *)((char *)pTone + (((g_svmToneBase * 0x10) + g_svmTone) * 32) + 0x12) + g_svmAdsr2Bias;
    pTone = g_svmTn;
    g_svmVoiceRegDirty[gSvmVoiceNo] |= 0x30;
}
