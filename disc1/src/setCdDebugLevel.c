/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdDebugLevel;

/* Sets the CD debug level to level and returns the previous level. */ s32 setCdDebugLevel(s32 level) {
    s32 previous;

    previous = gCdDebugLevel;
    gCdDebugLevel = level;
    return previous;
}
