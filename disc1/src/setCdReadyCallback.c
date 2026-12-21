/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdCallbackReady;

/* Sets the CD ready callback to callback and returns the previous callback. */ s32 setCdReadyCallback(s32 callback) {
    s32 previous;

    previous = gCdCallbackReady;
    gCdCallbackReady = callback;
    return previous;
}
