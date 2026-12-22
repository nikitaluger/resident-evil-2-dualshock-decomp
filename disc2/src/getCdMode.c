/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gCdMode;

/**
 * Returns the CD drive mode byte last sent with the Setmode command, or 0 before any mode is set.
 */
u8 getCdMode(void) {
    return gCdMode;
}
