/* identical to func_8008ACC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 dsCmdIndex;
extern u8 dsCmdCount[];
s32 dsSystemStatus(s32 arg0);
void cdIssueQueuedCommand(u8 arg0, s32 arg1);

/**
 * Dispatches the next queued DS/CD command when the drive is idle and a queued command is pending.
 * Reads the current queue entry and forwards its command byte and argument to the CD command issuer.
 */
void cdDispatchPendingCommand(void) {
    s32 status;
    register s32 *cmdCountPtr;
    s32 *entry;

    status = dsSystemStatus(0);
    if (status == 1) {
        cmdCountPtr = dsCmdCount;
        if ((*cmdCountPtr > 0) && (dsSystemStatus(0) == status)) {
            entry = (s32 *)((u8 *)dsCmdCount - 0xC8 + dsCmdIndex * 0x18);
            if (*entry != 0) {
                cdIssueQueuedCommand(*(u8 *)((u8 *)entry + 4), *(s32 *)((u8 *)entry + 0xC));
            }
        }
    }
}
