void mem_cpy(u8 *, u8 *, s32);
void func_8005A338(void);

typedef struct {
    s32 f0;
    s32 f4;
} Queue;

typedef struct {
    s32 f0;
    s32 f4;
} Entry;

typedef struct {
    u8 pad0[8];
    u8 *f8;
    s32 fC;
    u8 *f10;
    u8 pad14[0x60 - 0x14];
    Queue *q60;
} Room;

typedef struct {
    u8 pad0[0x213C];
    Room *room;
    u8 pad2140[4];
    u8 *f2144;
    u8 pad2148[0x3988 - 0x2148];
    s32 f3988;
} Game;

extern Game gGame;

#define ENTRY(idx_) ((Entry *)((u8 *)pG->room->q60 + (idx_) * 8 + pG->room->q60->f0))

/**
 * Compacts the room RBJ entry queue by removing entries whose Rbj_set_flg bit is set. Copies surviving
 * entry data down to close gaps, rebuilds the entry table, then shifts following room data and the
 * free-work pointer to reclaim the freed space.
 */
void roomCompactQueue(void) {
    Game *pG;
    u32 entryCount;
    s32 dataPos;
    s32 keptCount;
    u32 lastEntry;
    u32 i;
    s32 entryOff;
    s32 copySize;
    s32 moveDelta;
    s32 step;
    s32 shiftSize;
    u8 *relocDst;
    s32 pad[2];
    Queue *q;

    pG = &gGame;
    if (pG->room->q60 != NULL) {
        entryCount = (u32)pG->room->q60->f4;
        dataPos = ENTRY(0)->f0;
        keptCount = 0;
        if (entryCount != 0) {
            lastEntry = entryCount - 1;
            i = 0;
            do {
                entryOff = ENTRY(i)->f0;
                if (pG->f3988 >= 0) {
                    if (dataPos != entryOff) {
                        if (i != lastEntry) {
                            copySize = ENTRY(i + 1)->f4 - entryOff;
                        } else {
                            copySize = pG->room->q60->f0 - entryOff;
                        }
                        mem_cpy((u8 *)pG->room->q60 + dataPos, (u8 *)pG->room->q60 + entryOff, copySize);
                        moveDelta = entryOff - dataPos;
                        ENTRY(keptCount)->f0 = ENTRY(i)->f0 - moveDelta;
                        *(s32 *)((s32)pG->room->q60->f0 + ((s32)(u8 *)pG->room->q60 + keptCount * 8) + 4) = *(s32 *)((s32)pG->room->q60->f0 + ((s32)(u8 *)pG->room->q60 + i * 8) + 4) - moveDelta;
                    }
                    if (i != lastEntry) {
                        step = ENTRY(i + 1)->f0 - entryOff;
                    } else {
                        step = pG->room->q60->f0 - entryOff;
                    }
                    dataPos += step;
                    keptCount += 1;
                }
                i += 1;
                pG->f3988 = pG->f3988 * 2;
            } while (i < entryCount);
        }
        mem_cpy((u8 *)pG->room->q60 + dataPos, (u8 *)pG->room->q60 + pG->room->q60->f0, keptCount * 8);
        pG->room->q60->f0 = dataPos;
        pG->room->q60->f4 = keptCount;
        dataPos += keptCount * 8;
        relocDst = (u8 *)pG->room->q60 + dataPos;
        shiftSize = (s32)(pG->room->f8 - relocDst);
        mem_cpy(relocDst, pG->room->f8, (s32)(pG->room->f10 - pG->room->f8));
        pG->room->f8 -= shiftSize;
        pG->room->fC -= shiftSize;
        pG->f2144 = pG->room->f10 - shiftSize;
        func_8005A338();
    }
}
