/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdTransferCommand;

/**
 * Returns the CD transfer command byte used when restarting a read.
 */
u8 cdGetTransferCom(void) {
    return gCdTransferCommand;
}
