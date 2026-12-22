/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gVideoMode;

/**
 * Stores a new video mode in gVideoMode and returns the mode that was active before, so callers can
 * restore it; getVideoMode reads the same global.
 */
s32 setVideoMode(s32 mode) {
    s32 oldMode;

    oldMode = gVideoMode;
    gVideoMode = mode;
    return oldMode;
}
