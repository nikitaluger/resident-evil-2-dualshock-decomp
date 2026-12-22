/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_cdReadyCallback;

/**
 * Installs a new CD ready callback in g_cdReadyCallback and returns the previous one. The callback is
 * invoked from the CD interrupt path when a data-ready event arrives.
 */
s32 setCdReadyCallback(s32 callback) {
    s32 oldCallback;

    oldCallback = g_cdReadyCallback;
    g_cdReadyCallback = callback;
    return oldCallback;
}
