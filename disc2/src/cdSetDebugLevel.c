/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdDebugLevel;

/**
 * Sets the CD driver's debug verbosity level and returns the previous value. initCdSystem uses it to
 * clear the debug level during CD subsystem initialization.
 */
s32 cdSetDebugLevel(s32 level) {
    s32 previousLevel;

    previousLevel = gCdDebugLevel;
    gCdDebugLevel = level;
    return previousLevel;
}
