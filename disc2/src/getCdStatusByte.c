/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdControllerStatus;

/**
 * Returns the low byte of the cached CD controller status. cdStatus() masks it to 8 bits and callers
 * test individual bits (such as 0x20) to see whether a CD command or transfer is ready.
 */
u8 getCdStatusByte(void) {
    return gCdControllerStatus;
}
