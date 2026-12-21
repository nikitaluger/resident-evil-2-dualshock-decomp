extern char gSpuVoiceUnk6[];
extern char gSregBuffer3[];
extern char gSregBuffer4[];
extern char gSregBuffer5[];
extern u8 gSvSregDirty[];
extern s32 gSvEnvxHist[];
extern s32 *gSvProgAtr;
extern s32 *gSvVagAtr;
extern u16 svDamper;
extern u8 gSvToneBank;
extern u8 gSvCurTone;
extern u16 gSvCurToneVagIdx;
extern s16 gCurrentSvmVoice;
extern s16 gSvCurVoiceOffset[];
extern s16 gSvCurField1E;

/**
 * Programs the SPU for the note just selected on the current voice: sets the voice's key-on level,
 * clears its bit from the envelope history, and copies the program and VAG attribute words into the
 * Sreg shadow. Marks the Sreg dirty so the shadow is flushed to the hardware.
 */
void svmDoAllocate(void) {
    s32 *pVagAtr;
    u8 __repair_frame[8];
    s32 envIdx;
    s32 *pMask;
    s16 *pVoiceOffset;

    envIdx = 0;
    pVoiceOffset = &gSvCurVoiceOffset[0]; { }
    *pVoiceOffset = gCurrentSvmVoice * 8;
    gSvCurField1E = gSvCurTone + gSvToneBank * 0x10;
    *(u16 *)(gSpuVoiceUnk6 + gCurrentSvmVoice * 0x36) = 0x7FFF;
    { for (; envIdx < 16; envIdx++) {
        *(gSvEnvxHist + envIdx) &= ~(1 << *((&gSvCurVoiceOffset[0]) - 1));
    } }
    if ((s16)(gSvCurToneVagIdx & 1) > 0) {
        *(u16 *)(gSregBuffer3 + gSvCurVoiceOffset[0] * 2) = *(u16 *)((char *)gSvProgAtr + ((((s16)gSvCurToneVagIdx - 1) / 2) * 0x10) + 0xC);
        gSvSregDirty[gCurrentSvmVoice] |= 8;
    } else {
        *(u16 *)(gSregBuffer3 + gSvCurVoiceOffset[0] * 2) = *(u16 *)((char *)gSvProgAtr + ((((s16)gSvCurToneVagIdx - 1) / 2) * 0x10) + 0xE);
        gSvSregDirty[gCurrentSvmVoice] |= 8;
    }
    pVagAtr = gSvVagAtr;
    *(u16 *)(gSregBuffer4 + *(&gSvCurVoiceOffset[0]) * 2) = *(u16 *)((char *)pVagAtr + (((gSvToneBank * 0x10) + gSvCurTone) * 32) + 0x10);
    *(u16 *)(gSregBuffer5 + *(&gSvCurVoiceOffset[0]) * 2) = *(u16 *)((char *)pVagAtr + (((gSvToneBank * 0x10) + gSvCurTone) * 32) + 0x12) + svDamper;
    pVagAtr = gSvVagAtr;
    gSvSregDirty[gCurrentSvmVoice] |= 0x30;
}
