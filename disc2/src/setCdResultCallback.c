/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_cdResultCallback;

/**
 * Stores the CD result callback function pointer used by the CD command queue.
 */
void setCdResultCallback(s32 callback) {
    g_cdResultCallback = callback;
}
