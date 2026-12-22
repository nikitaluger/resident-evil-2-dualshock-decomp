/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_cdReadyCallbacks;

/**
 * Stores the CD ready callback function pointer used by the CD command queue.
 */
void setCdReadyCallbacks(s32 callback) {
    g_cdReadyCallbacks = callback;
}
