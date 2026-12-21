typedef unsigned char uc;
typedef void (*DslCB)(uc, uc*);
typedef struct { uc minute; uc second; uc sector; uc pad; } DslLOC;
typedef struct {
    int id;
    uc cmd;
    uc param[4];
    uc* paramPtr;
    DslCB callback;
    int count;
} DsCommandEntry;
typedef struct {
    DsCommandEntry entries[8];
    int head;
    int cur;
    int len;
} DsQueue;
typedef struct {
    uc cmd;
    uc param[4];
    uc* paramPtr;
    DslCB callback;
} DsStep;
extern DsQueue gDsQueue;
extern int gDsCommandId;
extern DsCommandEntry* DsCQAlloc(void);
extern void CdMemcpy(uc* dst, uc* src);
extern int CdSystemStatus(int);
extern void DsCQStart(void);
extern int cdPosToFrameCount(DslLOC* pos);
static inline int queueLen(void) { return gDsQueue.len; }
static inline void queuePush(void) { ++gDsQueue.len; }
/**
 * Build and enqueue a CD command sequence (pause, set mode, seek to position,
 * then the requested command) and start the queue when the CD system is idle.
 * Returns the assigned command id, or 0 if the position is invalid or the
 * queue cannot fit the sequence.
 */
int DsQueueCommandForPos(uc mode, DslLOC* pos, uc cmd, DslCB callback, int count)
{
    DsStep steps[5];
    int n;
    for (n = 0; n < 5; ++n) {
        steps[n].cmd = 0;
        steps[n].paramPtr = 0;
        steps[n].callback = 0;
    }
    n = 0;
    steps[0].cmd = 9;
    n = 1;
    steps[n].cmd = 0xE;
    steps[n].param[0] = mode;
    steps[n].paramPtr = steps[n].param;
    ++n;
    if (cdPosToFrameCount(pos) < 0) {
        return 0;
    }
    steps[n].cmd = 2;
    *(DslLOC*)steps[n].param = *pos;
    steps[n].paramPtr = steps[n].param;
    ++n;
    switch (cmd) {
    case 0x15:
    case 0x16: {
        DsStep* step;
        DsCommandEntry* entry;
        int total;
        int i;
        int cmdId;
        steps[n].cmd = cmd;
        steps[n].callback = callback;
        step = steps;
        total = n + 1;
        if (queueLen() + total > 8) {
            return 0;
        }
        cmdId = ++gDsCommandId;
        for (i = 0; i < total; ++step, ++i) {
            entry = DsCQAlloc();
            if (entry == 0) {
                return 0;
            }
            entry->id = cmdId;
            entry->cmd = step->cmd;
            if (step->paramPtr != 0) {
                CdMemcpy(entry->param, step->param);
                entry->paramPtr = entry->param;
            } else {
                entry->paramPtr = 0;
            }
            entry->callback = step->callback;
            entry->count = count;
            queuePush();
        }
        if (CdSystemStatus(0) == 1 && gDsQueue.entries[gDsQueue.cur].id == cmdId) {
            DsCQStart();
        }
        return cmdId;
    }
    case 3:
    case 6:
    case 0x1B: {
        DsStep* step;
        DsCommandEntry* entry;
        int total;
        int i;
        int cmdId;
        steps[n].cmd = cmd;
        steps[n].callback = callback;
        step = steps;
        total = n + 1;
        if (queueLen() + total > 8) {
            return 0;
        }
        cmdId = ++gDsCommandId;
        for (i = 0; i < total; ++step, ++i) {
            entry = DsCQAlloc();
            if (entry == 0) {
                return 0;
            }
            entry->id = cmdId;
            entry->cmd = step->cmd;
            if (step->paramPtr != 0) {
                CdMemcpy(entry->param, step->param);
                entry->paramPtr = entry->param;
            } else {
                entry->paramPtr = 0;
            }
            entry->callback = step->callback;
            entry->count = count;
            queuePush();
        }
        if (CdSystemStatus(0) == 1 && gDsQueue.entries[gDsQueue.cur].id == cmdId) {
            DsCQStart();
        }
        return cmdId;
    }
    }
    return 0;
}
