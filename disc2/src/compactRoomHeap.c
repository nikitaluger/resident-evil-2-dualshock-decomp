/* identical to func_8004A414 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void memCopyBytes(u8 *, u8 *, s32);
void roomLoadSoundBank(void);

typedef struct {
    s32 usedBytes;
    s32 numEntries;
} Queue;

typedef struct {
    s32 ofs;
    s32 end;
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

extern Game gGpuWork;

#define ENTRY(idx_) ((Entry *)((u8 *)pG->room->q60 + (idx_) * 8 + pG->room->q60->usedBytes))
#define ENTRY_END(idx_) (*(s32 *)((s32)pG->room->q60->usedBytes + ((s32)(u8 *)pG->room->q60 + (idx_) * 8) + 4))

/**
 * Compacts the current room's allocation queue: walks the live entries, slides
 * each block down over the freed gaps, and compresses the entry table itself.
 * The heap region that follows the queue is then moved down by the space
 * reclaimed and the room pointers into it are rebased.
 */
void compactRoomHeap(void) {
    Game *pG;
    u32 entryCount;
    s32 dstOfs;
    s32 kept;
    u32 lastIdx;
    u32 i;
    s32 srcOfs;
    s32 len;
    s32 delta;
    s32 adv;
    s32 shift;
    u8 *dst;
    s32 pad[2];
    Queue *q;

    pG = &gGpuWork;
    if (pG->room->q60 != NULL) {
        entryCount = (u32)pG->room->q60->numEntries;
        dstOfs = ENTRY(0)->ofs;
        kept = 0;
        if (entryCount != 0) {
            lastIdx = entryCount - 1;
            i = 0;
            do {
                srcOfs = ENTRY(i)->ofs;
                if (pG->f3988 >= 0) {
                    if (dstOfs != srcOfs) {
                        if (i != lastIdx) {
                            len = ENTRY(i + 1)->end - srcOfs;
                        } else {
                            len = pG->room->q60->usedBytes - srcOfs;
                        }
                        memCopyBytes((u8 *)pG->room->q60 + dstOfs, (u8 *)pG->room->q60 + srcOfs, len);
                        delta = srcOfs - dstOfs;
                        ENTRY(kept)->ofs = ENTRY(i)->ofs - delta;
                        ENTRY_END(kept) = ENTRY_END(i) - delta;
                    }
                    if (i != lastIdx) {
                        adv = ENTRY(i + 1)->ofs - srcOfs;
                    } else {
                        adv = pG->room->q60->usedBytes - srcOfs;
                    }
                    dstOfs += adv;
                    kept += 1;
                }
                i += 1;
                pG->f3988 = pG->f3988 * 2;
            } while (i < entryCount);
        }
        memCopyBytes((u8 *)pG->room->q60 + dstOfs, (u8 *)pG->room->q60 + pG->room->q60->usedBytes, kept * 8);
        pG->room->q60->usedBytes = dstOfs;
        pG->room->q60->numEntries = kept;
        dstOfs += kept * 8;
        dst = (u8 *)pG->room->q60 + dstOfs;
        shift = (s32)(pG->room->f8 - dst);
        memCopyBytes(dst, pG->room->f8, (s32)(pG->room->f10 - pG->room->f8));
        pG->room->f8 -= shift;
        pG->room->fC -= shift;
        pG->f2144 = pG->room->f10 - shift;
        roomLoadSoundBank();
    }
}
