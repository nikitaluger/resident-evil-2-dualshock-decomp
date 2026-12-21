extern u8 gSvSregDirty[];
extern u8 gSregBuffer[];
extern u8 D_800DCCB2[];

/**
 * Sets one SPU voice's left and right volume words in the SReg buffer (0x10 bytes per voice) and marks
 * both halves dirty so updateSeRequests flushes them. Returns 0, or -1 when the voice number is out of
 * the 0..0x17 range.
 */
s16 svmSetVoiceVolumeReg(s16 voice, s16 volLeft, s16 volRight) {
    if (voice >= 0 && voice < 0x18) {
        *(s16 *)((gSregBuffer + 0x2) + voice * 0x10) = volRight;
        *(s16 *)(gSregBuffer + voice * 0x10) = volLeft;
        gSvSregDirty[voice] |= 3;
        return 0;
    }
    return -1;
}
