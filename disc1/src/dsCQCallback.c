extern s32 gDsCmdResult[];
extern s8 gDsCmdResultCode;
extern s32 gDsQueueCurrentSlot[];
extern u8 gDsQueueCount[];
extern void (*gDsCommandHook)(s32 arg0, u8 *arg1);
void cdResultCopy(u8 *arg0);
void dsCQPush(s32 arg0, s32 arg1, u8 *arg2);
void dsCQPop(void);
void dsCQIssue(u8 arg0, s32 arg1);
s32 CdSystemStatus(s32 arg0);

/**
 * CD interrupt callback for the Ds command queue. On CdlComplete it advances the
 * in-flight entry index (wrapping at 8); on CdlDiskError it backs up and spends one
 * retry, or re-queues the failure through the entry's callback and pops it.
 * Afterwards it runs the registered Ds hook and, when the drive is ready, starts
 * the next queued command.
 */
void dsCQCallback(u8 event, u8 *param) {
    register s32 *queueIndex;
    u8 *queueBase;
    u8 *cmdEntry;
    s32 *curCmd;
    s32 nextIndex;
    s32 wrapped;
    s32 nextWrapped;
    s32 cdCommandStatusCode;
    register s32 *pendingCount;
    s32 *nextEntry;
    s32 retryCount;
    s32 remainingRetries;

    queueIndex = gDsQueueCurrentSlot;
    queueBase = (u8 *)queueIndex - 0xC4;
    cmdEntry = queueBase + *queueIndex * 0x18;
    if (*(s32 *)cmdEntry != 0) {
        curCmd = gDsCmdResult;
        *curCmd = *(s32 *)cmdEntry;
        gDsCmdResultCode = event;
        cdResultCopy((u8 *)curCmd + 5);
        switch (event & 0xFF) {
        case 2:
            nextIndex = *queueIndex + 1;
            wrapped = nextIndex < 8;
            nextWrapped = nextIndex;
            if (wrapped == 0) {
                nextWrapped = 0;
            }
            if (*(s32 *)(queueBase + nextWrapped * 0x18) != *(s32 *)cmdEntry) {
                dsCQPush(*(s32 *)cmdEntry, 2, param);
                if (*(void (**)(s32, u8 *))(cmdEntry + 0x10) != NULL) {
                    (*(void (**)(s32, u8 *))(cmdEntry + 0x10))(2, param);
                }
                dsCQPop();
            } else {
                *queueIndex = nextIndex;
                if (wrapped == 0) {
                    *queueIndex = 0;
                }
            }
            break;
        case 5:
            retryCount = *(s32 *)(cmdEntry + 0x14);
            if ((retryCount > 0) || (retryCount == -1)) {
                s32 prevOfs = -1;
                *queueIndex = queueIndex[prevOfs];
                remainingRetries = *(s32 *)(cmdEntry + 0x14);
                if (remainingRetries != -1) {
                    *(s32 *)(cmdEntry + 0x14) = remainingRetries - 1;
                }
            } else {
                dsCQPush(*(s32 *)cmdEntry, 5, param);
                if (*(void (**)(s32, u8 *))(cmdEntry + 0x10) != NULL) {
                    (*(void (**)(s32, u8 *))(cmdEntry + 0x10))(5, param);
                }
                dsCQPop();
            }
            break;
        }
    }
    if (gDsCommandHook != NULL) {
        gDsCommandHook(event & 0xFF, param);
    }
    cdCommandStatusCode = CdSystemStatus(0);
    if (cdCommandStatusCode == 1) {
        pendingCount = (s32 *)gDsQueueCount;
        if ((*pendingCount > 0) && (CdSystemStatus(0) == cdCommandStatusCode)) {
            nextEntry = (s32 *)((u8 *)gDsQueueCount - 0xC8 + gDsQueueCurrentSlot[0] * 0x18);
            if (*nextEntry != 0) {
                dsCQIssue(*(u8 *)((u8 *)nextEntry + 4), *(s32 *)((u8 *)nextEntry + 0xC));
            }
        }
    }
}
