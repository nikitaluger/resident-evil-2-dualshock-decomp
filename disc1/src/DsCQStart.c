extern u8 gDsQueueCurrentSlot[];
s32 CdSystemStatus(s32 arg0);
s32 dsCQIssue(u8 arg0, s32 arg1);

/**
 * Starts the head of the Ds CD command queue: if the CD drive is idle and the current entry is
 * pending, issues its command code and parameter. Returns nonzero when a command was issued, zero
 * otherwise.
 */
s32 DsCQStart(void) {
    s32 *pQueueIndex;
    u8 *pCmdEntry;

    if (CdSystemStatus(0) == 1) {
        pQueueIndex = gDsQueueCurrentSlot;
        pCmdEntry = (u8 *)gDsQueueCurrentSlot - 0xC4 + *pQueueIndex * 0x18;
        if (*(s32 *)pCmdEntry != 0) {
            return dsCQIssue(pCmdEntry[4], *(s32 *)(pCmdEntry + 0xC)) != 0;
        }
        return 0;
    }
    return 0;
}
