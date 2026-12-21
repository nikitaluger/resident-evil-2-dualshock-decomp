void cdReset(void);
void VSyncCallback(s32, s32);
extern s32 gCdReadyCallbackEnabled;
extern s32 gCdCallbackSync;
extern s32 gCdCallbackReady;

/**
 * Resets the CD subsystem's callback state: disables the ready callback, resets the drive, clears the
 * sync and ready flags and re-arms the CD handler with zero arguments. Used when tearing down or
 * reinitializing CD streaming.
 */
void cdResetCallbackState(void) {
    gCdReadyCallbackEnabled = 0;
    cdReset();
    gCdCallbackSync = 0;
    gCdCallbackReady = 0;
    VSyncCallback(0, 0);
}
