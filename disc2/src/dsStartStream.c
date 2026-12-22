/* identical to func_8008C74C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gMovieBcdUpdateBlocked;
void movieSlotFinished(void);
void dsStreamSyncCallback(void);
void *cdSyncIntInstall(void *arg0);
void *cdSetSyncCallback(void *arg0);
s32 dsEnqueueCommand(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/**
 * Starts a disc-stream read at a CD position, swapping in streaming callbacks when the flag word asks
 * for it and enqueueing the seek/read command.
 */
s32 dsStartStream(s32 arg0, s32 arg1) {
    s32 result;
    void *oldReadCallback;
    void *oldSyncCallback;

    if (arg1 & 0x100) {
        if (arg1 & 0x20) {
            gMovieBcdUpdateBlocked = 0;
        } else {
            gMovieBcdUpdateBlocked = 1;
        }
        oldReadCallback = cdSyncIntInstall((void *)movieSlotFinished);
        oldSyncCallback = cdSetSyncCallback((void *)dsStreamSyncCallback);
        result = dsEnqueueCommand(arg1 & 0xFF, arg0, 0x1B, 0, -1);
        if (result == 0) {
            cdSyncIntInstall(oldReadCallback);
            cdSetSyncCallback(oldSyncCallback);
            return 0;
        }
        return result;
    }
    return dsEnqueueCommand(arg1 & 0xFF, arg0, 0x1B, 0, -1);
}
