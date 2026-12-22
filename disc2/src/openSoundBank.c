/* identical to func_80085398 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* draft from the matched look-alike func_80085368 (100% similar), tried by autopilot */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 svmVabOpen();

/**
 * Opens a VAB sound bank with allocation mode 1 and returns the assigned VAB slot/id.
 */
s16 openSoundBank(s32 vabData, s16 vabId, s32 spuAddr) {
    return svmVabOpen(vabData, vabId, 1, spuAddr);
}
