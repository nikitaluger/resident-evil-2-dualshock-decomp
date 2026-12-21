/* identical to func_8008C74C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D4C24;
void movieSlotFinished(void);
void func_8008C7E4(void);
void *func_8008CC58(void *arg0);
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
            D_800D4C24 = 0;
        } else {
            D_800D4C24 = 1;
        }
        oldReadCallback = func_8008CC58((void *)movieSlotFinished);
        oldSyncCallback = cdSetSyncCallback((void *)func_8008C7E4);
        result = dsEnqueueCommand(arg1 & 0xFF, arg0, 0x1B, 0, -1);
        if (result == 0) {
            func_8008CC58(oldReadCallback);
            cdSetSyncCallback(oldSyncCallback);
            return 0;
        }
        return result;
    }
    return dsEnqueueCommand(arg1 & 0xFF, arg0, 0x1B, 0, -1);
}
