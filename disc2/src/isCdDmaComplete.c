/* identical to func_8008BEFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 cdDmaTransfer();                                /* extern */

/**
 * Reports whether a CD-to-memory DMA transfer finished successfully: cdDmaTransfer returns 0 on
 * completion, so this yields true when it is 0. Callers use it to tell a completed transfer from a
 * failed one.
 */
s32 isCdDmaComplete(void) {
    return cdDmaTransfer() == 0;
}
