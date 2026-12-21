extern u8 *spuRegs;
extern u32 gSpuKeyOnMirror;

/**
 * Finds the lowest voice set in voiceMask and returns a 2-bit state for it: bit 0 is set while the
 * voice is still keyed on, bit 1 when its ADSR envelope level has reached zero, so 0 or 3 means the
 * voice is free. Returns -1 when no voice bit is set.
 */
s32 spuGetVoiceState(u32 voiceMask) {
    s32 voice;
    s32 bitIndex;
    u16 envLevel;

    voice = -1;
    for (bitIndex = 0; bitIndex < 0x18; bitIndex++) {
        if (voiceMask & (1 << bitIndex)) {
            voice = bitIndex;
            break;
        }
    }
    if (voice == -1) {
        return -1;
    }
    envLevel = *(u16 *)(spuRegs + ((voice << 4) + 0xC));
    if (gSpuKeyOnMirror & (1 << voice)) {
        if (envLevel != 0) {
            return 1;
        }
        return 3;
    }
    return (envLevel != 0) * 2;
}
