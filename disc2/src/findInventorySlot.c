extern u8 g_maxItemSlots;
extern u8 g_itemIdBySlot[];

/**
 * Scans inventory slots for empty entries (item id == 0). When mode is 0, returns the index of the
 * first empty slot; otherwise returns the total number of empty slots, or -1 if none were found.
 */
u32 findInventorySlot(u32 mode) {
    u32 slotIndex;
    u32 emptyCount;
    s32 byteOffset;
    u32 result;
    u8 *pMax;

    slotIndex = 0;
    emptyCount = 0;
    pMax = &g_maxItemSlots;
    byteOffset = 0;
    while (1) {
        if (*(g_itemIdBySlot + byteOffset) == 0) {
            emptyCount += 1;
            if (mode == 0) {
                return slotIndex;
            }
        }
        byteOffset += 4;
        slotIndex += 1;
        if (slotIndex >= *pMax) {
            result = -1U;
            if (mode != 0) {
                result = emptyCount;
            }
            return result;
        }
    }
}
