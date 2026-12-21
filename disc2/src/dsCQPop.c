extern s8 dsCmdQueue[];
extern s32 dsCmdHead[];
extern s32 dsCmdIndex;

/**
 * Pops a command group off the CD command ring: while commands are pending and
 * the next slot still carries the same command id as the one just popped, it
 * clears the slot, advances the head (wrapping at 8) and decrements the pending
 * count. The working head is then published to dsCmdIndex.
 */
void dsCQPop(void) {
    s32 *pHead;
    s32 *pCmdCount;
    u8 *queueBase;
    s32 *pHeadLoop;
    s32 curCmdId;
    s32 clearCount;
    u8 *clearPtr;
    u8 *entry;

    pHead = dsCmdHead;
    pCmdCount = pHead + 2;
    queueBase = (u8 *)pHead - 0xC0;
    curCmdId = *(s32 *)(dsCmdQueue + (*pHead * 0x18));
    pHeadLoop = pHead;
loop_1:
    if (*pCmdCount > 0) {
        clearCount = 3;
        entry = (void *)((dsCmdHead[0] * 0x18) + (s32)queueBase);
        clearPtr = (void *)((3) + (s32)entry);
        *(s32 *)entry = 0;
        *(u8 *)(entry + 4) = 0;
        do {
            *(u8 *)(clearPtr + 5) = 0;
            clearCount -= 1;
            clearPtr -= 1;
        } while (clearCount >= 0);
        *(s32 *)(entry + 0xC) = 0;
        *(s32 *)(entry + 0x10) = 0;
        *(s32 *)(entry + 0x14) = 0;
        *pHeadLoop += 1;
        if (*pHeadLoop >= 8) {
            *pHeadLoop = 0;
        }
        *(pHeadLoop + 2) -= 1;
        if (*(s32 *)(dsCmdQueue + (*pHeadLoop * 0x18)) == curCmdId) {
            goto loop_1;
        }
    }
    dsCmdIndex = dsCmdHead[0];
}
