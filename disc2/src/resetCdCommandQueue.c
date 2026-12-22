/* identical to func_8008A254 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void clearCdCmdEntry();
void enableCdCommand();
void resetCdCommand();
extern s32 gCdResultData;
extern s8 gCdResultCode;
extern char gCdResultPayload[];
extern s32 gCdPrimaryCmdStatus;
extern s8 gCdPrimaryCmdCode;
extern char gCdPrimaryCmdPayload[];
extern s32 gCdSecondaryCmdStatus;
extern s8 gCdSecondaryCmdCode;
extern char gCdSecondaryCmdPayload[];
extern u8 dsCmdQueue[];
extern s32 dsCmdHead;
extern s32 dsCmdIndex;
extern s32 dsCmdCount;
extern char dsCmdIds[];
extern s32 dsCmdQueueIdx;
extern s32 dsCmdCallback;
extern s32 gCdSyncCallback;

/**
 * Resets the CD command queue: stops CD command processing, clears the callbacks, the per-channel
 * result records and every queued command entry, resets the queue indices and re-enables processing.
 * Returns 1.
 */
s32 resetCdCommandQueue(void) {
    u8 *pCmdEntry;
    s32 cmdIndex;
    s32 offset;
    s32 i;

    resetCdCommand();
    i = 0;
    dsCmdCallback = 0;
    gCdSyncCallback = 0;
    gCdSecondaryCmdStatus = 0;
    gCdPrimaryCmdStatus = 0;
    gCdResultData = 0;
    gCdSecondaryCmdCode = 0;
    gCdPrimaryCmdCode = 0;
    gCdResultCode = 0;
    do {
        *(gCdResultPayload + i) = 0;
        *(gCdPrimaryCmdPayload + i) = 0;
        *(gCdSecondaryCmdPayload + i) = 0;
        i += 1;
    } while (i < 8);
    cmdIndex = 0;
    pCmdEntry = dsCmdQueue;
    do {
        clearCdCmdEntry(pCmdEntry);
        cmdIndex += 1;
        pCmdEntry += 0x18;
    } while (cmdIndex < 8);
    offset = 0x70;
    dsCmdIndex = 0;
    dsCmdHead = 0;
    dsCmdCount = 0;
    do {
        *(s32 *)(dsCmdIds + offset) = 0;
        offset -= 0x10;
    } while (offset >= 0);
    dsCmdQueueIdx = 0;
    enableCdCommand();
    return 1;
}
