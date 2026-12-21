extern u8 *gCurrentRoom;
extern u8 gGame[];

/**
 * Collects the SCA collision records of the current room that can take part
 * in a hit/floor query: a record is kept when its Type, Id and Floor all
 * intersect the given masks. The matching record pointers are written to the
 * hit list at gGame+0x3908 (at most 32, null-terminated), which the SCA
 * hit-check routines then walk.
 */
void scaSearchHitData(u32 typeMask, s32 idMask, u32 floorMask) {
    register u8 **ppHit;
    register ScaData *pEntry;
    register ScaData *pEnd;
    register ScaHead *pHead;
    register u32 count;
    register u8 *pGlobal;

    count = 0;
    pGlobal = gGame;
    ppHit = (u8 **)(pGlobal + 0x3908);
    *ppHit = 0;
    pHead = *(ScaHead **)(gCurrentRoom + 0x20);
    pEntry = (ScaData *)pHead;
    pEnd = pEntry + pHead->Num;
skip_entry:
    goto advance_entry;
scan_entry:
    if ((pEntry->Type & typeMask) == 0) {
        goto skip_entry;
    }
    if ((pEntry->Id & idMask) == 0) {
        goto skip_entry;
    }
    if ((pEntry->Floor & floorMask) == 0) {
        goto skip_entry;
    }
    *ppHit++ = (u8 *)pEntry;
    *ppHit = 0;
    count++;
    if (count == 32) {
        return;
    }
advance_entry:
    if (++pEntry != pEnd) {
        goto scan_entry;
    }
}
