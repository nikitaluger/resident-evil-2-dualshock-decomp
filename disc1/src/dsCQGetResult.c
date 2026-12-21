typedef unsigned char uc;
typedef struct {
    int id;          /* command id */
    uc status;       /* CD status byte handed back to the caller */
    uc result[8];    /* CD command result block */
} DsResult;
typedef struct {
    DsResult entries[8];
    int head;        /* index one past the newest completed command */
} DsRing;
extern DsRing gDsResultRing;
extern DsResult gDsResultTmp;
extern int dsSyncWait(void *p);
extern void cdResultCopy(void *dst, void *src);
static inline int ringHead(void) { return gDsResultRing.head; }
/* 7 means the command is (or was) in the ring; 0 means it has not been seen. */
static inline int ringState(int id)
{
    int idx = ringHead();
    int i;
    for (i = 0; i < 8; ++i) {
        if (gDsResultRing.entries[idx].id == id) {
            return 7;
        }
        if (++idx >= 8) {
            idx = 0;
        }
    }
    if (id < gDsResultRing.entries[ringHead()].id) {
        return 7;
    }
    return 0;
}
/* Newest completed command result, or 0 when the ring is empty. */
static inline DsResult* lastEntry(void)
{
    int idx = ringHead() - 1;
    if (idx < 0) {
        idx = 7;
    }
    if (gDsResultRing.entries[idx].id != 0) {
        gDsResultTmp = gDsResultRing.entries[idx];
        return &gDsResultTmp;
    }
    return 0;
}
/* Walks the ring backwards from the newest entry looking for a command id. */
static inline DsResult* findResult(int id)
{
    int idx = ringHead() - 1;
    int i;
    if (idx < 0) {
        idx = 7;
    }
    if (id != 0) {
        for (i = 0; i < 8; ++i) {
            if (gDsResultRing.entries[idx].id == id) {
                gDsResultTmp = gDsResultRing.entries[idx];
                return &gDsResultTmp;
            }
            if (--idx < 0) {
                idx = 7;
            }
        }
        return 0;
    }
    if (gDsResultRing.entries[idx].id != 0) {
        gDsResultTmp = gDsResultRing.entries[idx];
        return &gDsResultTmp;
    }
    return 0;
}
/** Fetches the result of a finished CD command-queue entry. When id is non-zero
 *  it waits for the CD subsystem and searches the completion ring for that id;
 *  id 0 returns the newest entry. The 8 result bytes are copied to the caller's
 *  buffer and the CD status is returned, or 6 when no entry is available. */
int dsCQGetResult(int id, uc* result)
{
    DsResult* entry;
    if (id != 0) {
        dsSyncWait(0);
        if (ringState(id) == 7) {
            entry = findResult(id);
        } else {
            return 0;
        }
    } else {
        entry = lastEntry();
    }
    if (entry == 0) {
        return 6;
    }
    cdResultCopy(result, entry->result);
    return entry->status;
}
