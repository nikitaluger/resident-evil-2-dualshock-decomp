/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSwapState;

/* Stores value in gSwapState and returns the previous value held there. */ s32 setAndReturnPrevious(s32 value) {
    s32 prev;

    prev = gSwapState;
    gSwapState = value;
    return prev;
}
