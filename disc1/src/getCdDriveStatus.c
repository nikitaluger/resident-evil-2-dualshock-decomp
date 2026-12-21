/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
u8 getCdDriveStatusByte(void); /* matched callee */
/**
 * Returns the CD drive status byte as an s32 (zero-extended). Callers check bits such as 0x20 (read
 * active) to detect CD read state/errors.
 */
s32 getCdDriveStatus(void) {
    return getCdDriveStatusByte() & 0xFF;
}
