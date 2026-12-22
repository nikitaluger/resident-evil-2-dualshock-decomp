/* identical to func_8008235C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80081A00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuUpdateVoiceRegisterBits();

/**
 * Updates the SPU reverb-enable (EON) bits for the given voice mask using the specified
 * set/clear/replace mode. Thin wrapper over spuUpdateVoiceRegisterBits targeting the EON register pair
 * at 0x1F801D98/0x1F801D9A.
 */
void spuUpdateReverbVoiceBits(s32 mode, s32 voiceMask) {
    spuUpdateVoiceRegisterBits(mode, voiceMask, 204, 205);
}
