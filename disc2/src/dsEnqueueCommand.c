/* DSL (disc-streaming) command queue types. */
typedef unsigned char uc;
typedef void (*DsCallback)(uc, uc*);
typedef struct { uc minute; uc second; uc sector; uc pad; } DsCdPos;
typedef struct {
    int id;
    uc cmd;
    uc param[4];
    uc* paramPtr;
    DsCallback callback;
    int count;
} DsCmdEntry;
typedef struct {
    DsCmdEntry entries[8];
    int head;
    int cur;
    int len;
} DsCmdQueue;
typedef struct {
    uc cmd;
    uc param[4];
    uc* paramPtr;
    DsCallback callback;
} DsCmdStep;

extern DsCmdQueue dsCmdQueue;
extern int dsCommandId;
extern DsCmdEntry* dsCmdQueueAlloc(void);
extern void dsCopyParam(uc* dst, uc* src);
extern int dsSystemStatus(int index);
extern void dsCmdQueueStart(void);
extern int cdBcdPosToSector(DsCdPos* pos);
extern void getCdSuccessCount(void*);
static inline int dsQueueLen(void) { return dsCmdQueue.len; }
static inline void dsQueuePush(void) { ++dsCmdQueue.len; }

/**
 * Builds a DSL command sequence (set mode, seek to the CD position, then run the requested command),
 * enqueues it in the 8-slot command ring and returns the new command id. Returns 0 when the position
 * is invalid, the queue is full or an entry can't be allocated, and starts the queue when it is idle.
 */
int dsEnqueueCommand(uc mode, DsCdPos* pos, uc command, DsCallback callback, int count)
{
    DsCmdStep steps[5];
    int numSteps;
    for (numSteps = 0; numSteps < 5; ++numSteps) {
        steps[numSteps].cmd = 0;
        steps[numSteps].paramPtr = 0;
        steps[numSteps].callback = 0;
    }
    numSteps = 0;
    steps[0].cmd = 9;
    numSteps = 1;
    steps[numSteps].cmd = 0xE;
    steps[numSteps].param[0] = mode;
    steps[numSteps].paramPtr = steps[numSteps].param;
    ++numSteps;
    if (cdBcdPosToSector(pos) < 0) {
        return 0;
    }
    steps[numSteps].cmd = 2;
    *(DsCdPos*)steps[numSteps].param = *pos;
    steps[numSteps].paramPtr = steps[numSteps].param;
    ++numSteps;
    switch (command) {
    case 0x15:
    case 0x16: {
        DsCmdStep* step;
        DsCmdEntry* entry;
        int total;
        int i;
        int id;
        steps[numSteps].cmd = command;
        steps[numSteps].callback = callback;
        step = steps;
        total = numSteps + 1;
        if (dsQueueLen() + total > 8) {
            return 0;
        }
        id = ++dsCommandId;
        for (i = 0; i < total; ++step, ++i) {
            entry = dsCmdQueueAlloc();
            if (entry == 0) {
                return 0;
            }
            entry->id = id;
            entry->cmd = step->cmd;
            if (step->paramPtr != 0) {
                dsCopyParam(entry->param, step->param);
                entry->paramPtr = entry->param;
            } else {
                entry->paramPtr = 0;
            }
            entry->callback = step->callback;
            entry->count = count;
            dsQueuePush();
        }
        if (dsSystemStatus(0) == 1 && dsCmdQueue.entries[dsCmdQueue.cur].id == id) {
            dsCmdQueueStart();
        }
        return id;
    }
    case 3:
    case 6:
    case 0x1B: {
        DsCmdStep* step;
        DsCmdEntry* entry;
        int total;
        int i;
        int id;
        steps[numSteps].cmd = command;
        steps[numSteps].callback = callback;
        step = steps;
        total = numSteps + 1;
        if (dsQueueLen() + total > 8) {
            return 0;
        }
        id = ++dsCommandId;
        for (i = 0; i < total; ++step, ++i) {
            entry = dsCmdQueueAlloc();
            if (entry == 0) {
                return 0;
            }
            entry->id = id;
            entry->cmd = step->cmd;
            if (step->paramPtr != 0) {
                dsCopyParam(entry->param, step->param);
                entry->paramPtr = entry->param;
            } else {
                entry->paramPtr = 0;
            }
            entry->callback = step->callback;
            entry->count = count;
            dsQueuePush();
        }
        if (dsSystemStatus(0) == 1 && dsCmdQueue.entries[dsCmdQueue.cur].id == id) {
            dsCmdQueueStart();
        }
        return id;
    }
    }
    return 0;
}
