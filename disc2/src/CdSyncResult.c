/* identical to func_8008A8C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char uc;
typedef struct {
    int id;
    uc status;
    uc result[8];
} DsResult;
typedef struct {
    DsResult entries[8];
    int head;
} DsRing;
extern DsRing dsCmdIds;
extern DsResult gCdSyncResultTmp;
extern int cdWaitSync(void *p);
extern void copy8(void *dst, void *src);
#define dsRing dsCmdIds
#define dsResultTmp gCdSyncResultTmp
#define DS_sync cdWaitSync
#define rescpy copy8
static inline int ringHead(void) { return dsRing.head; }
static inline int ringState(int id)
{
    int idx = ringHead();
    int i;
    for (i = 0; i < 8; ++i) {
        if (dsRing.entries[idx].id == id) {
            return 7;
        }
        if (++idx >= 8) {
            idx = 0;
        }
    }
    if (id < dsRing.entries[ringHead()].id) {
        return 7;
    }
    return 0;
}
static inline DsResult* lastEntry(void)
{
    int idx = ringHead() - 1;
    if (idx < 0) {
        idx = 7;
    }
    if (dsRing.entries[idx].id != 0) {
        dsResultTmp = dsRing.entries[idx];
        return &dsResultTmp;
    }
    return 0;
}
static inline DsResult* findResult(int id)
{
    int idx = ringHead() - 1;
    int i;
    if (idx < 0) {
        idx = 7;
    }
    if (id != 0) {
        for (i = 0; i < 8; ++i) {
            if (dsRing.entries[idx].id == id) {
                dsResultTmp = dsRing.entries[idx];
                return &dsResultTmp;
            }
            if (--idx < 0) {
                idx = 7;
            }
        }
        return 0;
    }
    if (dsRing.entries[idx].id != 0) {
        dsResultTmp = dsRing.entries[idx];
        return &dsResultTmp;
    }
    return 0;
}
/**
 * Looks up a queued CD sync result by id (or the most recent one when id is 0), copies its 8 result
 * bytes into the caller's buffer and returns the entry's status. Returns 0 when the requested id has
 * not completed yet, or 6 when no result is available.
 */
int CdSyncResult(int id, uc* result)
{
    DsResult* entry;
    if (id != 0) {
        DS_sync(0);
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
    rescpy(result, entry->result);
    return entry->status;
}
