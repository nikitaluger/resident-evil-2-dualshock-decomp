/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_cdVsyncCallbacks;

/**
 * Stores the CD vsync callback function pointer used by the CD command queue.
 */
void setCdVsyncCallback(s32 callback) {
    g_cdVsyncCallbacks = callback;
}
