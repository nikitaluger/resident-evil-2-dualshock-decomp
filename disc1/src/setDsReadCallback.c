/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gDsReadCallback;

/* Sets the DS read callback to callback and returns the previous callback. */ s32 setDsReadCallback(s32 callback) {
    s32 previous;

    previous = gDsReadCallback;
    gDsReadCallback = callback;
    return previous;
}
