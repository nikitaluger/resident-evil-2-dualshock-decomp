void setupCutAndRoomWork(u8);
u32 CheckPointInVcutArea(s8 *, s8 *);
extern s32 gGpuWork;
extern void *g_vcutEntry;
extern u8 gCurCutId;

/**
 * Scans the v-cut trigger entries belonging to the current cut: an enabled entry whose floor
 * matches (0xFF = any) and whose quad contains the player switches to the entry's next cut id.
 * When nothing triggers and useCurFloor is set, the current floor's cut is applied instead.
 */
s32 vcutTriggerCheck(s32 useCurFloor) {
    s32 *pGameWork = &gGpuWork;
    VcutEntry *pEntry;
    u8 entryFloor;
    u8 cutId;

    pEntry = (VcutEntry *)((u8 *)g_vcutEntry + 0x14);
    if (pEntry->cutId == gCurCutId) {
        do {
            if (pEntry->enabled != 0) {
                entryFloor = pEntry->floor;
                if (entryFloor == 0xFF || entryFloor == *(u8 *)((u8 *)pGameWork + PLAYER_FLOOR_ENTRY)) {
                    if (CheckPointInVcutArea((s8 *)((u8 *)pGameWork + PLAYER_POS_XZ), (s8 *)pEntry) != 0) {
                        cutId = pEntry->nextCutId;
                        goto block_11;
                    }
                }
            }
            pEntry++;
        } while (pEntry->cutId == *(u8 *)((u8 *)pGameWork + PLAYER_FLOOR_CUR));
    }
    if (useCurFloor == 0) {
        return 0;
    }
    cutId = *(u8 *)((u8 *)pGameWork + PLAYER_FLOOR_CUR);
block_11:
    setupCutAndRoomWork((s8) cutId);
    return 1;
}
