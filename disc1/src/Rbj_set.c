typedef struct {
    s32 entryOfs;
    u8 count;
} RBJ_DATA;

typedef struct {
    u8 pad[0x60];
    RBJ_DATA *pRbj;
} ROOM_WORK_HEAD;

typedef struct {
    u32 flags;
    s32 data;
} RBJ_HIT;

typedef struct {
    s32 flags;
    u8 pad[0x190 - 4];
    void *pData;
    void *pLink;
} HIT_SLOT;

typedef struct {
    s32 System_flg;
    u8 pad4[0x60];
    s32 Status_flg;
    u8 pad68[0x214 - 0x68];
    void *pData;
    void *pLink;
    u8 pad21C[0x2A4 - 0x21C];
    HIT_SLOT *slots[64];
    u8 padArr[0x4CB4 - (0x2A4 + 64 * 4)];
    s16 Mode;
} GLOBAL_FLAGS;

extern ROOM_WORK_HEAD *gCurrentRoom;
extern GLOBAL_FLAGS gSystemFlg;

/**
 * Registers the current room's RBJ hit entries. Walks the RBJ record list and,
 * for every entry flag bit that is set, stores a pointer to the hit record's
 * data and to its linked data in the primary hit slots or the indexed slot
 * table. Which flag bits are honoured depends on the system/status flags and
 * on the game mode.
 */
void Rbj_set(void) {
    RBJ_DATA *pRbj;
    s32 *pHitOfs;
    s32 *pDataOfs;
    RBJ_HIT *pHit;
    u32 flags;
    void **ppTarget;
    u8 count;
    u8 idx;
    HIT_SLOT *pSlot;
    GLOBAL_FLAGS *g;
    HIT_SLOT **pSlots;

    pRbj = gCurrentRoom->pRbj;
    idx = 0;
    if (pRbj != NULL) {
        g = &gSystemFlg;
        ppTarget = &g->pData;
        pSlots = g->slots;
        count = pRbj->count;
        pHitOfs = (s32 *)((u8 *)pRbj + pRbj->entryOfs);
        pDataOfs = pHitOfs + 1;
        do {
            pHit = (RBJ_HIT *)((u8 *)pRbj + *pHitOfs);
            flags = pHit->flags;
            if (g->System_flg & 0x01000000) {
                switch (g->Mode) {
                case 0:
                case 3:
                    if (flags & 1) {
                        *ppTarget = (u8 *)pHit + 4;
                        ppTarget[1] = (u8 *)pRbj + *pDataOfs;
                    }
                    break;
                case 1:
                case 2:
                    if (flags & 2) {
                        g->pData = (u8 *)pHit + 4;
                        g->pLink = (u8 *)pRbj + *pDataOfs;
                    }
                    break;
                default:
                    break;
                }
                idx++;
                flags >>= 1;
            } else if (g->Status_flg & 0x02000000) {
                if ((s32)flags < 0) {
                    g->pData = (u8 *)pHit + 4;
                    g->pLink = (u8 *)pRbj + *pDataOfs;
                }
            } else {
                if (flags & 1) {
                    g->pData = (u8 *)pHit + 4;
                    g->pLink = (u8 *)pRbj + *pDataOfs;
                }
            }
            flags >>= 1;
            if (flags != 0) {
                do {
                    if (flags & 1) {
                        pSlot = pSlots[idx];
                        if (pSlot->flags & 1) {
                            pSlot->pData = (u8 *)pHit + 4;
                            pSlots[idx]->pLink = (u8 *)pRbj + *pDataOfs;
                        }
                    }
                    flags >>= 1;
                    idx++;
                } while (flags != 0);
            }
            pDataOfs += 2;
            pHitOfs += 2;
            idx = 0;
        } while (--count != 0);
    }
}
