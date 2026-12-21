/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 cdDmaTransfer();                                /* extern */

/**
 * Calls cdDmaTransfer() and returns nonzero when it reports success (return value 0). Thin wrapper
 * used as a callable entry point/status check.
 */
s32 cdDmaTransferSuccess(void) {
    return cdDmaTransfer() == 0;
}
