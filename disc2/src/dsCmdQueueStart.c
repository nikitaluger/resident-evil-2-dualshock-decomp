/* identical to func_80089DE0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 dsCmdIndex[];
s32 dsSystemStatus(s32 arg0);
s32 cdIssueQueuedCommand(u8 arg0, s32 arg1);

/* Starts the next queued CD command when the drive is idle (status 1). Returns 1 if a command was issued, 0 otherwise. */ s32 dsCmdQueueStart(void) {
    s32 *cmdIndexPtr;
    u8 *queueEntry;

    if (dsSystemStatus(0) == 1) {
        cmdIndexPtr = dsCmdIndex;
        queueEntry = (u8 *)dsCmdIndex - 0xC4 + *cmdIndexPtr * 0x18;
        if (*(s32 *)queueEntry != 0) {
            return cdIssueQueuedCommand(queueEntry[4], *(s32 *)(queueEntry + 0xC)) != 0;
        }
        return 0;
    }
    return 0;
}
