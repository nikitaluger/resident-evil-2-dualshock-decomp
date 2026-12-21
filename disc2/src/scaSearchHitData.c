struct ScaData {
    u8 pad[8];
    u16 id;
    u16 type;
    s32 floor;
};
extern u8 *gRoomWork;
extern u8 gGpuWork[];

/**
 * Searches room SCA collision entries matching the given type/id/floor masks
 * and collects pointers to matching entries into the GPU work hit-data list.
 */
void scaSearchHitData(u32 typeMask, s32 idMask, u32 floorMask) {
    register u8 **pOut;
    register struct ScaData *pEntry;
    register struct ScaData *pEnd;
    register u8 *pHead;
    register u32 count;
    register u8 *pGpu;

    count = 0;
    pGpu = gGpuWork;
    pOut = (u8 **)(pGpu + 0x3908);
    *pOut = 0;
    pHead = *(u8 **)(gRoomWork + 0x20);
    pEntry = (struct ScaData *)pHead;
    pEnd = pEntry + *(s32 *)(pHead + 4);
next_entry:
    goto loop_end;
loop2:
    if ((pEntry->type & typeMask) == 0) {
        goto next_entry;
    }
    if ((pEntry->id & idMask) == 0) {
        goto next_entry;
    }
    if ((pEntry->floor & floorMask) == 0) {
        goto next_entry;
    }
    *pOut++ = (u8 *)pEntry;
    *pOut = 0;
    count++;
    if (count == 32) {
        return;
    }
loop_end:
    if (++pEntry != pEnd) {
        goto loop2;
    }
}
