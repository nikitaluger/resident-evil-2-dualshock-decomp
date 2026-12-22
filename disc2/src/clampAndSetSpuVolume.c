/* identical to func_800835E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile u16 *gSpuRegisterBase;

/* Clamps a 6-bit SPU control value to 0..0x3F (negatives become 0) and stores it in bits 8-13 of the SPU control register at 0x1F801DD4, leaving the noise-frequency and reverb bits untouched. Returns the clamped value. */ s32 clampAndSetSpuVolume(s32 volume) {
    s32 clamped;

    if (volume < 0) {
        clamped = 0;
    } else {
        clamped = volume;
        if (clamped >= 0x40) {
            clamped = 0x3F;
        }
    }
    gSpuRegisterBase[0xD5] = (gSpuRegisterBase[0xD5] & 0xC0FF) | ((clamped & 0x3F) << 8);
    return clamped;
}
