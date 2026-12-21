/* adapted from similar verified C in spuUpdateNoiseVoiceBits in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuUpdateVoiceRegisterBits();

/**
 * Updates SPU reverb-voice register bits by delegating to spuUpdateVoiceRegisterBits with the REV
 * register pair (0xCC/0xCD).
 */
void spuUpdateReverbVoiceBits(s32 mode, s32 voiceMask) {
    spuUpdateVoiceRegisterBits(mode, voiceMask, 204, 205);
}
