/* identical to func_8007A280 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void InterruptCallback(s32, s32);
void VSyncCallback(s32);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
extern s32 gSsEndLock;
extern s32 gSsEndCallbackArg;
extern u8 gSsEndUseVSyncCallback;
extern u8 gSsEndBusy;
extern u8 gSsEndMode;

/**
 * Finalizes the sound-system end sequence when unlocked: clears the busy flag, dispatches the pending
 * VSync/interrupt callback based on the current mode, then marks the sound system as ended.
 */
void ssEnd(void) {
    if (gSsEndLock == 0) {
        gSsEndBusy = 0;
        if (gSsEndMode != 0x7F) {
            EnterCriticalSection();
            if (gSsEndUseVSyncCallback != 0) {
                VSyncCallback(0);
                gSsEndUseVSyncCallback = 0;
            } else if (gSsEndMode == 0) {
                InterruptCallback(0, gSsEndCallbackArg);
                gSsEndCallbackArg = 0;
            } else {
                InterruptCallback(6, 0);
            }
            ExitCriticalSection();
            gSsEndMode = 0x7F;
        }
    }
}
