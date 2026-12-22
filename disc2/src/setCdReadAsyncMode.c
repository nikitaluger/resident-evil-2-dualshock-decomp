/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u32 gCdReadAsync;

/* Sets the CD read async mode flag when the requested value is 0 or 1. */ void setCdReadAsyncMode(u32 mode) {
    if (mode < 2U) {
        gCdReadAsync = mode;
    }
}
