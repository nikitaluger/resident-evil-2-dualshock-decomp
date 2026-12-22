/* identical to func_80085338 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 svmVabOpen();

/**
 * Convenience wrapper around svmVabOpen that lets the SPU allocator place the bank: opens the VAB data
 * with the requested slot id, allocMode 0 (allocate SPU memory) and spuAddr 0. Returns the VAB slot
 * id, or -1 on failure.
 */
s16 svmVabOpenAlloc(s32 vabData, s16 requestedId) {
    return svmVabOpen(vabData, requestedId, 0, 0);
}
