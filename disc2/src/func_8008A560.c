/* identical to func_8008A5A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern DsQueue D_800C3D70;
extern int D_800AD1E8;
extern DsCommandEntry* func_80089B8C(void);
extern void func_8008BCF8(uc* dst, uc* src);
extern int func_8008B0C4(int);
extern void func_80089D98(void);
extern int func_8008BFF8(DslLOC* pos);
extern void func_8008B184(void*);
#define dsQueue D_800C3D70
#define dsCommandId D_800AD1E8
#define DS_CQ_alloc func_80089B8C
#define parcpy func_8008BCF8
#define DS_system_status func_8008B0C4
#define DS_CQ_start func_80089D98
#define DsPosToInt func_8008BFF8
static inline int queueLen(void) { return dsQueue.len; }
static inline void queuePush(void) { ++dsQueue.len; }
static inline int newId(void) { return ++dsCommandId; }
int func_8008A560(uc mode, DslLOC* pos, uc com, DslCB func, int count)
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
    if (DsPosToInt(pos) < 0) {
        return 0;
    }
    steps[n].cmd = 2;
    *(DslLOC*)steps[n].param = *pos;
    steps[n].paramPtr = steps[n].param;
    ++n;
    switch (com) {
    case 0x15:
    case 0x16: {
        DsStep* step;
        DsCommandEntry* e;
        int total;
        int i;
        int id;
        steps[n].cmd = com;
        steps[n].callback = func;
        step = steps;
        total = n + 1;
        if (queueLen() + total > 8) {
            return 0;
        }
        id = ++dsCommandId;
        for (i = 0; i < total; ++step, ++i) {
            e = DS_CQ_alloc();
            if (e == 0) {
                return 0;
            }
            e->id = id;
            e->cmd = step->cmd;
            if (step->paramPtr != 0) {
                parcpy(e->param, step->param);
                e->paramPtr = e->param;
            } else {
                e->paramPtr = 0;
            }
            e->callback = step->callback;
            e->count = count;
            queuePush();
        }
        if (DS_system_status(0) == 1 && dsQueue.entries[dsQueue.cur].id == id) {
            DS_CQ_start();
        }
        return id;
    }
    case 3:
    case 6:
    case 0x1B: {
        DsStep* step;
        DsCommandEntry* e;
        int total;
        int i;
        int id;
        steps[n].cmd = com;
        steps[n].callback = func;
        step = steps;
        total = n + 1;
        if (queueLen() + total > 8) {
            return 0;
        }
        id = ++dsCommandId;
        for (i = 0; i < total; ++step, ++i) {
            e = DS_CQ_alloc();
            if (e == 0) {
                return 0;
            }
            e->id = id;
            e->cmd = step->cmd;
            if (step->paramPtr != 0) {
                parcpy(e->param, step->param);
                e->paramPtr = e->param;
            } else {
                e->paramPtr = 0;
            }
            e->callback = step->callback;
            e->count = count;
            queuePush();
        }
        if (DS_system_status(0) == 1 && dsQueue.entries[dsQueue.cur].id == id) {
            DS_CQ_start();
        }
        return id;
    }
    }
    return 0;
}
