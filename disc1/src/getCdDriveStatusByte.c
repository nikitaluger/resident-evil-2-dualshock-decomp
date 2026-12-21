/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdDriveStatus;

/**
 * Returns the raw CD drive status byte from gCdDriveStatus.
 */
u8 getCdDriveStatusByte(void) {
    return gCdDriveStatus;
}
