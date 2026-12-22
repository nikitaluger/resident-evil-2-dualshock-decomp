/* identical to func_8008B014 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void cdResetIntr(void);
void setVblankCallback(s32, s32);
extern s32 gCdCommandQueue;
extern s32 g_cdSyncCallback;
extern s32 g_cdReadyCallback;

/**
 * Clears the CD command queue and sync/ready callbacks, resets CD interrupt state, then dispatches the
 * CD interrupt handler reset entry.
 */
void resetCdQueueAndCallbacks(void) {
    gCdCommandQueue = 0;
    cdResetIntr();
    g_cdSyncCallback = 0;
    g_cdReadyCallback = 0;
    setVblankCallback(0, 0);
}
