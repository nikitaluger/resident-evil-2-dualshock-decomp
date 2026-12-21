extern u8 gSvSregDirty[];
extern u8 gSregBuffer[];

/**
 * Sets the left/right volume of one SPU voice. The 0-127 MIDI volumes are
 * scaled up to the 14-bit SPU range (0x81 per step) and stored in the SPU
 * register shadow, 0x10 bytes per voice; the voice's SREG dirty bits are
 * marked so the shadow is flushed to the hardware.
 * Returns 0 on success, or -1 when the voice number is outside 0-0x17.
 */
s16 svmSetVoiceVolume(s16 voice, s16 voll, s16 volr) {
    s16 spuVolL;
    s16 spuVolR;

    if (voice >= 0 && voice < 0x18) {
        spuVolL = voll * 0x81;
        spuVolR = volr * 0x81;
        *(s16 *)((gSregBuffer + 0x2) + voice * 0x10) = spuVolR;
        *(s16 *)(gSregBuffer + voice * 0x10) = spuVolL;
        gSvSregDirty[voice] |= 3;
        return 0;
    }
    return -1;
}
