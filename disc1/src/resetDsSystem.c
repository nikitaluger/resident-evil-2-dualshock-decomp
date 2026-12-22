void dsClearQueueEntry();
void cdEnableSystem();
void cdDisableSystem();
extern s32 gDsCmdResult;
extern s8 gDsCmdResultCode;
extern char gDsCmdResultData[];
extern s32 gCdCmdResult;
extern s8 gCdCmdResultCode;
extern char gCdCmdResultData[];
extern s32 gCdDataResult;
extern s8 gCdDataResultCode;
extern char gCdDataResultData[];
extern u8 gDsQueue[];
extern s32 gDsQueueHead;
extern s32 gDsQueueCurrentSlot;
extern s32 gDsQueueCount;
extern char gDsResultRing[];
extern s32 gDsResultRingHead;
extern s32 gDsCommandHook;
extern s32 gDsEventHook;

/**
 * Resets the DS (disc) command system: disables the CD system, clears command/data result state and
 * hooks, clears all queue entries and the result ring, then re-enables the CD system. Returns 1.
 */
s32 resetDsSystem(void) {
    u8 *queueEntry;
    s32 queueIndex;
    s32 ringOffset;
    s32 resultIndex;

    cdDisableSystem();
    resultIndex = 0;
    gDsCommandHook = 0;
    gDsEventHook = 0;
    gCdDataResult = 0;
    gCdCmdResult = 0;
    gDsCmdResult = 0;
    gCdDataResultCode = 0;
    gCdCmdResultCode = 0;
    gDsCmdResultCode = 0;
    do {
        *(gDsCmdResultData + resultIndex) = 0;
        *(gCdCmdResultData + resultIndex) = 0;
        *(gCdDataResultData + resultIndex) = 0;
        resultIndex += 1;
    } while (resultIndex < 8);
    queueIndex = 0;
    queueEntry = gDsQueue;
    do {
        dsClearQueueEntry(queueEntry);
        queueIndex += 1;
        queueEntry += 0x18;
    } while (queueIndex < 8);
    ringOffset = 0x70;
    gDsQueueCurrentSlot = 0;
    gDsQueueHead = 0;
    gDsQueueCount = 0;
    do {
        *(s32 *)(gDsResultRing + ringOffset) = 0;
        ringOffset -= 0x10;
    } while (ringOffset >= 0);
    gDsResultRingHead = 0;
    cdEnableSystem();
    return 1;
}
