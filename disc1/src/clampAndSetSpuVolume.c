extern volatile u16 *spuRegs;

/**
 * Clamps value to 0..63 and writes it into SPU register 0xD5 bits 8..13 (shifted by 8),
 * returning the clamped value. Sound register helper used by the tone/volume setup code.
 */
s32 clampAndSetSpuVolume(s32 value) {
    s32 clamped;

    if (value < 0) {
        clamped = 0;
    } else {
        clamped = value;
        if (clamped >= 0x40) {
            clamped = 0x3F;
        }
    }
    spuRegs[0xD5] = (spuRegs[0xD5] & 0xC0FF) | ((clamped & 0x3F) << 8);
    return clamped;
}
