/* identical to func_8008A254 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void clearCdCmdEntry();
void enableCdCommand();
void resetCdCommand();
extern s32 gCdResultData;
extern s8 D_800C3D44;
extern char D_800C3D45[];
extern s32 D_800C3D50;
extern s8 D_800C3D54;
extern char D_800C3D55[];
extern s32 D_800C3D60;
extern s8 D_800C3D64;
extern char D_800C3D65[];
extern u8 dsCmdQueue[];
extern s32 dsCmdHead;
extern s32 dsCmdIndex;
extern s32 dsCmdCount;
extern char dsCmdIds[];
extern s32 dsCmdQueueIdx;
extern s32 dsCmdCallback;
extern s32 D_800DCC64;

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
    D_800DCC64 = 0;
    D_800C3D60 = 0;
    D_800C3D50 = 0;
    gCdResultData = 0;
    D_800C3D64 = 0;
    D_800C3D54 = 0;
    D_800C3D44 = 0;
    do {
        *(D_800C3D45 + i) = 0;
        *(D_800C3D55 + i) = 0;
        *(D_800C3D65 + i) = 0;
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
