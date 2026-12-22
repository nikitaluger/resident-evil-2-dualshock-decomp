/* identical to func_80088578 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_cdSyncCallback;
extern s32 g_cdReadyCallback;
extern s32 g_cdLastStatus;
extern s32 g_cdLastResult;

void resetCallback(void);
void InterruptCallback();
void cdInterruptDispatch(void);

/**
 * Restores the BIOS callback state and reinstalls the game's CD interrupt handler: clears the pending
 * sync/ready callbacks plus the last CD status/result bytes, resets the BIOS callbacks, then hooks the
 * CD-ROM interrupt with cdInterruptDispatch. Called when the CD subsystem is re-initialised.
 */
void cdResetCallbacks(void) {
    g_cdReadyCallback = 0;
    g_cdSyncCallback = 0;
    g_cdLastResult = 0;
    g_cdLastStatus = 0;
    resetCallback();
    InterruptCallback(2, cdInterruptDispatch);
}
