/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 cdReadDoneCallback;

/**
 * Installs a new CD read-done callback in cdReadDoneCallback and returns the previous one.
 * cdReadSectorHandler and cdReadSectorDone invoke it when a sector read finishes.
 */
s32 setCdReadDoneCallback(s32 callback) {
    s32 oldCallback;

    oldCallback = cdReadDoneCallback;
    cdReadDoneCallback = callback;
    return oldCallback;
}
