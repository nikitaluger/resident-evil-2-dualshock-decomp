s32 dsSystemStatus(s32 arg0);
void *dsCmdQueueAlloc(void);
s32 dsCmdQueueStart(void);
void dsCopyParam(u8 *arg0, u8 *arg1);
extern s32 dsCmdNeedsSetloc[];
extern s32 dsCommandId;
extern s32 dsCmdQueue[];
extern s32 dsCmdIndex;
extern s32 dsCmdCount;

/* Fills the next free CD command queue slot and, if the drive is idle on this
 * command, starts it.  Returns the new command id, or 0 when the queue is full. */
static inline s32 dsQueueCommand(s32 cmdType, u8 *param, s32 callback, s32 retryCount) {
    void *p;
    s32 id;
    if (dsCmdCount >= 8) {
        return 0;
    }
    id = ++dsCommandId;
    p = dsCmdQueueAlloc();
    *(s32 *)p = id;
    *(s8 *)((s8 *)p + 4) = cmdType;
    if (param != NULL) {
        dsCopyParam((s8 *)p + 5, param);
        *(s32 *)((s8 *)p + 0xC) = (s32)param;
    } else {
        *(s32 *)((s8 *)p + 0xC) = 0;
    }
    *(s32 *)((s8 *)p + 0x10) = callback;
    *(s32 *)((s8 *)p + 0x14) = retryCount;
    dsCmdCount += 1;
    if (dsSystemStatus(0) == 1) {
        if (*(s32 *)((s8 *)&dsCmdQueue[dsCmdIndex * 6]) == id) {
            dsCmdQueueStart();
        }
    }
    return id;
}

/**
 * Queues a CD command with its parameter block, completion callback and retry
 * count.  Commands flagged in dsCmdNeedsSetloc first queue a helper command (type 2)
 * carrying the same parameter block.  Returns 0 when the queue is full.
 */
s32 CdIssueCommand(s32 cmd, u8 *param, s32 callback, s32 retryCount) {
  s32 cmdType;
    s32 result;
  cmdType = cmd;
    if (dsCmdNeedsSetloc[cmdType & 0xFF] != 0 && param != NULL) {
        result = dsQueueCommand(2, param, 0, 0);
        if (result == 0) {
            return 0;
        }
    }
    return dsQueueCommand(cmdType, param, callback, retryCount);
}
