/* identical to func_8008A110 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void clearCdCmdEntry(void *arg0);
void setCdVsyncCallback(s32 arg0);
void setCdResultCallback(s32 arg0);
void setCdReadyCallbacks(s32 arg0);
s32 getCdCommandQueue(void);
void initCdSubsystem(void);
extern s32 gCdResultData;
extern s8 gCdResultCode;
extern char gCdResultPayload[];
extern s32 gCdPrimaryCmdStatus;
extern s8 gCdPrimaryCmdCode;
extern char gCdPrimaryCmdPayload[];
extern s32 gCdSecondaryCmdStatus;
extern s8 gCdSecondaryCmdCode;
extern char gCdSecondaryCmdPayload[];
extern char dsCmdQueue[];
extern s32 dsCmdHead;
extern s32 dsCmdIndex;
extern s32 dsCmdCount;
extern char dsCmdIds[];
extern s32 dsCmdQueueIdx;
extern s32 dsCmdCallback;
extern s32 gCdSyncCallback;
extern void dsCmdExec(void);
extern void cdDispatchPendingCommand(void);
extern void cdEnqueueCommand(void);

/* Clears the CD command/result buffers and arms the three CD command callbacks */ s32 initCdCommandQueue(void) {
    char *cmdEntry;
    s32 entry_idx;
    s32 clear_off;
    s32 clear_idx;

    if (getCdCommandQueue() != 0) {
        return 0;
    }
    clear_idx = 0;
    dsCmdCallback = 0;
    gCdSyncCallback = 0;
    gCdSecondaryCmdStatus = 0;
    gCdPrimaryCmdStatus = 0;
    gCdResultData = 0;
    gCdSecondaryCmdCode = 0;
    gCdPrimaryCmdCode = 0;
    gCdResultCode = 0;
    do {
        gCdResultPayload[clear_idx] = 0;
        gCdPrimaryCmdPayload[clear_idx] = 0;
        gCdSecondaryCmdPayload[clear_idx] = 0;
        clear_idx += 1;
    } while (clear_idx < 8);
    entry_idx = 0;
    cmdEntry = dsCmdQueue;
    do {
        clearCdCmdEntry(cmdEntry);
        entry_idx += 1;
        cmdEntry += 0x18;
    } while (entry_idx < 8);
    clear_off = 0x70;
    dsCmdIndex = 0;
    dsCmdHead = 0;
    dsCmdCount = 0;
    do {
        *(s32 *)(dsCmdIds + clear_off) = 0;
        clear_off -= 0x10;
    } while (clear_off >= 0);
    dsCmdQueueIdx = 0;
    initCdSubsystem();
    setCdResultCallback((s32)dsCmdExec);
    setCdReadyCallbacks((s32)cdEnqueueCommand);
    setCdVsyncCallback((s32)cdDispatchPendingCommand);
    return 1;
}
