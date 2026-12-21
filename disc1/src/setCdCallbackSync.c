/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gCdCallbackSync;

/* Sets the CD callback sync flag to value and returns the previous value. */ s32 setCdCallbackSync(s32 value) {
    s32 previous;

    previous = gCdCallbackSync;
    gCdCallbackSync = value;
    return previous;
}
