typedef struct RbjHeader {
    s32 entryOffset;   /* 0x00: byte offset from here to the entry table */
    u8 entryCount;     /* 0x04: number of entries in the table */
} RbjHeader;

typedef struct RoomWorkHead {
    u8 pad[0x60];
    RbjHeader *pRbj;   /* 0x60: the room's Rbj section */
} RoomWorkHead;

typedef struct RbjHit {
    u32 flags;         /* 0x00: bitmap of the sub-hits this entry owns */
    s32 payload;       /* 0x04: data installed when a sub-hit is active */
} RbjHit;

typedef struct RbjSubHit {
    s32 flags;         /* 0x000: bit 0 = this slot takes the hit data */
    u8 pad[0x190 - 4];
    void *p190;        /* 0x190: hit payload */
    void *p194;        /* 0x194: companion data from the entry table */
} RbjSubHit;

typedef struct RbjSysWork {
    s32 flags;         /* 0x000: system state bits */
    u8 pad4[0x60];
    s32 flags64;       /* 0x064: more system state bits */
    u8 pad68[0x214 - 0x68];
    void *pCurrentHit; /* 0x214: payload of the selected hit */
    void *pCurrentAux; /* 0x218: companion data of the selected hit */
    u8 pad21C[0x2A4 - 0x21C];
    RbjSubHit *subHit[64]; /* 0x2A4: per-bit sub-hit work entries */
    u8 padArr[0x4CB4 - (0x2A4 + 64 * 4)];
    s16 mode;          /* 0x4CB4: selects which hit bit applies */
} RbjSysWork;

extern RoomWorkHead *gRoomWork;
extern RbjSysWork gSysFlag;

/**
 * Activates the Rbj hit records selected by the current system mode.
 * For every entry of the room's Rbj table, the first active bit of its flag
 * bitmap becomes the current hit pair (payload and companion data), and each
 * further active bit fills the matching sub-hit work entry's two pointers.
 */
void setRbjHitTargets(void) {
    RbjHeader *rbj;
    s32 *pEntry;
    s32 *pEntry2;
    RbjHit *hit;
    u32 flags;
    void **pCurrentHit;
    u8 entryCount;
    u8 bitIndex;
    RbjSubHit *subHit;
    RbjSysWork *sys;
    RbjSubHit **subHitTable;

    rbj = gRoomWork->pRbj;
    bitIndex = 0;
    if (rbj != NULL) {
        sys = &gSysFlag;
        pCurrentHit = &sys->pCurrentHit;
        subHitTable = sys->subHit;
        entryCount = rbj->entryCount;
        pEntry = (s32 *)((u8 *)rbj + rbj->entryOffset);
        pEntry2 = pEntry + 1;
        do {
            hit = (RbjHit *)((u8 *)rbj + *pEntry);
            flags = hit->flags;
            if (sys->flags & 0x01000000) {
                switch (sys->mode) {
                case 0:
                case 3:
                    if (flags & 1) {
                        *pCurrentHit = (u8 *)hit + 4;
                        pCurrentHit[1] = (u8 *)rbj + *pEntry2;
                    }
                    break;
                case 1:
                case 2:
                    if (flags & 2) {
                        sys->pCurrentHit = (u8 *)hit + 4;
                        sys->pCurrentAux = (u8 *)rbj + *pEntry2;
                    }
                    break;
                default:
                    break;
                }
                bitIndex++;
                flags >>= 1;
            } else if (sys->flags64 & 0x02000000) {
                if ((s32)flags < 0) {
                    sys->pCurrentHit = (u8 *)hit + 4;
                    sys->pCurrentAux = (u8 *)rbj + *pEntry2;
                }
            } else {
                if (flags & 1) {
                    sys->pCurrentHit = (u8 *)hit + 4;
                    sys->pCurrentAux = (u8 *)rbj + *pEntry2;
                }
            }
            flags >>= 1;
            if (flags != 0) {
                do {
                    if (flags & 1) {
                        subHit = subHitTable[bitIndex];
                        if (subHit->flags & 1) {
                            subHit->p190 = (u8 *)hit + 4;
                            subHitTable[bitIndex]->p194 = (u8 *)rbj + *pEntry2;
                        }
                    }
                    flags >>= 1;
                    bitIndex++;
                } while (flags != 0);
            }
            pEntry2 += 2;
            pEntry += 2;
            bitIndex = 0;
        } while (--entryCount != 0);
    }
}
