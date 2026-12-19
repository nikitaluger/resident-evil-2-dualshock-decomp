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
extern DsRing D_800C3E3C;
extern DsResult D_800C3D30;
extern int func_8008B13C(void *p);
extern void func_8008BD40(void *dst, void *src);
#define dsRing D_800C3E3C
#define dsResultTmp D_800C3D30
#define DS_sync func_8008B13C
#define rescpy func_8008BD40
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
int func_8008A87C(int id, uc* result)
{
    DsResult* r;
    if (id != 0) {
        DS_sync(0);
        if (ringState(id) == 7) {
            r = findResult(id);
        } else {
            return 0;
        }
    } else {
        r = lastEntry();
    }
    if (r == 0) {
        return 6;
    }
    rescpy(result, r->result);
    return r->status;
}
