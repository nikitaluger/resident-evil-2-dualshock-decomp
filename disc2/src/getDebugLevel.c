/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gDebugLevel;

/**
 * Returns the current debug verbosity level used by asset-parsing diagnostics.
 */
u8 getDebugLevel(void) {
    return gDebugLevel;
}
