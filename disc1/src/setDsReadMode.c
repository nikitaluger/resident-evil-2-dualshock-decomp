/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 gDsReadMode;

/**
 * Sets the CD data read mode when the requested mode is within the supported range (0 or 1).
 */
void setDsReadMode(u32 mode) {
    if (mode < 2U) {
        gDsReadMode = mode;
    }
}
