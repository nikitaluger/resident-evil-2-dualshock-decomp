void dsClearQueueEntry(void *arg0);
void setCdIssueCallback(s32 arg0);
void setCdCommandCallback(s32 arg0);
void setCdEventHandler(s32 arg0);
s32 cdIsSystemActive(void);
void initCdSystem(void);
extern s32 gDsCmdResult;
extern s8 gDsCmdResultCode;
extern char gDsCmdResultData[];
extern s32 gCdCmdResult;
extern s8 gCdCmdResultCode;
extern char gCdCmdResultData[];
extern s32 gCdDataResult;
extern s8 gCdDataResultCode;
extern char gCdDataResultData[];
extern char gDsQueue[];
extern s32 gDsQueueHead;
extern s32 gDsQueueCurrentSlot;
extern s32 gDsQueueCount;
extern char gDsResultRing[];
extern s32 gDsResultRingHead;
extern s32 gDsCommandHook;
extern s32 gDsEventHook;
extern void dsCQCallback(void);
extern void dsCQIssueNext(void);
extern void handleCdEvent(void);

/**
 * Initializes the Ds CD command-queue system: clears the queue slots, the result ring and the CD
 * result buffers, installs the CD callbacks, and returns 1 on success. Returns 0 while the CD
 * subsystem is busy, so the caller retries.
 */
s32 initDsSystem(void) {
    char *queueEntry;
    s32 queueIndex;
    s32 ringOffset;
    s32 resultIndex;

    if (cdIsSystemActive() != 0) {
        return 0;
    }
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
        gDsCmdResultData[resultIndex] = 0;
        gCdCmdResultData[resultIndex] = 0;
        gCdDataResultData[resultIndex] = 0;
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
    initCdSystem();
    setCdCommandCallback((s32)dsCQCallback);
    setCdEventHandler((s32)handleCdEvent);
    setCdIssueCallback((s32)dsCQIssueNext);
    return 1;
}
