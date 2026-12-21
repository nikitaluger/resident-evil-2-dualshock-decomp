/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuUpdateVoiceRegisterBits();

/**
 * Updates SPU noise-voice register bits by delegating to spuUpdateVoiceRegisterBits with the NON
 * register pair (0xCA/0xCB).
 */
void spuUpdateNoiseVoiceBits(s32 mode, s32 voiceMask) {
    spuUpdateVoiceRegisterBits(mode, voiceMask, 0xCA, 0xCB);
}
