/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdDriveStatus;

/**
 * Returns the current CD drive status byte. Queried by CD read callbacks to decide how to handle read
 * progress.
 */
u8 cdGetStatus(void) {
    return gCdDriveStatus;
}
