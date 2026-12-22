/* identical to closeDiedemoResources in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSysFlag[];
extern s32 gDiedemoCamera;
void stopAllSeqAndCloseVabs(s32 *);
void taskExit(void);
/**
 * Closes the active death-demo: clears the diedemo camera state field, drops the related system flags,
 * stops all sequences and closes loaded VABs, then exits the task.
 */
void closeDiedemoResources(void) {
    s32 *sysFlags;
    s32 maskClearBit20;
    s32 maskClearBit30;
    s32 flags;
    maskClearBit20 = 0xFFEFFFFF;
    maskClearBit30 = 0xBFFFFFFF;
    sysFlags = gSysFlag;
    *(s16 *)((u8 *)&gDiedemoCamera + 0x1B6) = 0;
    flags = *sysFlags & ~0x100;
    flags &= maskClearBit20;
    flags &= maskClearBit30;
    *sysFlags = flags;
    stopAllSeqAndCloseVabs(sysFlags);
    taskExit();
}
