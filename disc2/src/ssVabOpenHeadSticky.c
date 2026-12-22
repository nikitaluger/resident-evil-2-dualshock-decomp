/* identical to func_80085398 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* draft from the matched look-alike func_80085368 (100% similar), tried by autopilot */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 svmVabOpen();

/**
 * Opens a VAB sound bank at a caller-chosen SPU address: a thin wrapper over svmVabOpen with
 * allocation mode 1 (use the given address instead of allocating SPU memory). Returns the VAB slot id,
 * or -1 if the bank is invalid or does not fit.
 */
s16 ssVabOpenHeadSticky(s32 vabData, s16 requestedId, s32 spuAddr) {
    return svmVabOpen(vabData, requestedId, 1, spuAddr);
}
