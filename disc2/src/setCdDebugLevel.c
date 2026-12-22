/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdDebugLevel;

/**
 * Sets the CD driver's debug verbosity level in gCdDebugLevel and returns the previous level.
 * cdCommandWait and cdInterruptHandler use it to decide whether to print extra drive diagnostics.
 */
s32 setCdDebugLevel(s32 level) {
    s32 oldLevel;

    oldLevel = gCdDebugLevel;
    gCdDebugLevel = level;
    return oldLevel;
}
