/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 svmVabOpen();

/**
 * Opens a VAB sound bank with automatic SPU memory allocation: forwards the bank address and requested
 * VAB id to svmVabOpen with mode 0 and no fixed address. Returns the VAB id, or -1 when the bank is
 * invalid or does not fit in SPU RAM.
 */
s16 svmVabOpenAuto(s32 vabAddr, s16 vabId) {
    return svmVabOpen(vabAddr, vabId, 0, 0);
}
