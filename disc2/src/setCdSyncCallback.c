/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_cdSyncCallback;

/**
 * Installs a new CD sync callback value and returns the previously installed one. This is used to save
 * and restore the current CD sync callback around operations that need a different handler.
 */
s32 setCdSyncCallback(s32 callback) {
    s32 previous;

    previous = g_cdSyncCallback;
    g_cdSyncCallback = callback;
    return previous;
}
