/* identical to func_80081A00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuUpdateVoiceRegisterBits();

/**
 * Updates the SPU noise-mode (NON) register bits for the given voice mask using the specified
 * set/clear/replace mode.
 */
void spuUpdateNoiseVoiceBits(s32 mode, s32 voiceMask) {
    spuUpdateVoiceRegisterBits(mode, voiceMask, 0xCA, 0xCB);
}
