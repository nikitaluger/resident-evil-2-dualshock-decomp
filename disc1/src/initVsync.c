extern s32 gVsyncCallbackTable[];
extern s32 vsyncCount;
extern s32 *pTimer1Mode;
extern void clearVsyncCallbacks(s32 *arg0, s32 arg1);
extern void InterruptCallback(s32 arg0, void *arg1);
extern s32 setVsyncCallback(s32 arg0, s32 arg1);
extern void runVsyncCallbacks(void);

/**
 * Initializes vsync handling: programs the hardware timer mode register, resets the vsync counter,
 * clears the 8-entry vsync callback table, registers runVsyncCallbacks on the VBLANK interrupt, and
 * returns the callback-slot setter for callers to install handlers.
 */
void *initVsync(void) {
    *pTimer1Mode = 0x107;
    vsyncCount = 0;
    clearVsyncCallbacks(gVsyncCallbackTable, 8);
    InterruptCallback(0, runVsyncCallbacks);
    return setVsyncCallback;
}
