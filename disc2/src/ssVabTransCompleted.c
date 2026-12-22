/* identical to func_80085DD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 ssVabTransCompletedBody(s16);                             /* extern */

/**
 * Checks whether a VAB SPU transfer has completed (or waits for completion when immediate is set), via
 * the inner transfer-completion handler.
 */
s16 ssVabTransCompleted(s16 immediate) {
    return ssVabTransCompletedBody(immediate);
}
