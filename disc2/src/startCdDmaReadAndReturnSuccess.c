/* identical to func_8008BEFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 cdStartDmaRead();                                /* extern */

/**
 * Starts a CD DMA read and returns nonzero when cdStartDmaRead reports success (0).
 */
s32 startCdDmaReadAndReturnSuccess(void) {
    return cdStartDmaRead() == 0;
}
