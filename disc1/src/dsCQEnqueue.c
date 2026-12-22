s32 CdSystemStatus(s32 arg0);
void *DsCQAlloc(void);
s32 DsCQStart(void);
void CdMemcpy(u8 *arg0, u8 *arg1);
extern s32 gDsCmdTypeFlags[];
extern s32 gDsCommandId;
extern s32 gDsQueue[];
extern s32 gDsQueueCurrentSlot;
extern s32 gDsQueueCount;

static inline s32 dsCQEnqueueOne(s32 type, u8 *name, s32 callback, s32 retry) {
    void *p;
    s32 id;
    if (gDsQueueCount >= 8) {
        return 0;
    }
    id = ++gDsCommandId;
    p = DsCQAlloc();
    *(s32 *)p = id;
    *(s8 *)((s8 *)p + 4) = type;
    if (name != NULL) {
        CdMemcpy((s8 *)p + 5, name);
        *(s32 *)((s8 *)p + 0xC) = (s32)name;
    } else {
        *(s32 *)((s8 *)p + 0xC) = 0;
    }
    *(s32 *)((s8 *)p + 0x10) = callback;
    *(s32 *)((s8 *)p + 0x14) = retry;
    gDsQueueCount += 1;
    if (CdSystemStatus(0) == 1) {
        if (*(s32 *)((s8 *)&gDsQueue[gDsQueueCurrentSlot * 6]) == id) {
            DsCQStart();
        }
    }
    return id;
}

/**
 * Enqueues one Ds command and returns its id (0 when the queue is full). When
 * the command type is flagged in gDsCmdTypeFlags and a name is supplied, a type-2
 * entry carrying the name is queued first. If the CD drive is idle the queue
 * is started immediately.
 */
s32 dsCQEnqueue(s32 type, u8 *name, s32 callback, s32 retry) {
    s32 cmdType;
    s32 result;
    cmdType = type;
    if (gDsCmdTypeFlags[cmdType & 0xFF] != 0 && name != NULL) {
        result = dsCQEnqueueOne(2, name, 0, 0);
        if (result == 0) {
            return 0;
        }
    }
    return dsCQEnqueueOne(cmdType, name, callback, retry);
}
