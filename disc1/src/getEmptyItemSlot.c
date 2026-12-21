extern u8 gInventorySlotCount;
extern u8 Inventory[];

/**
 * Scans the 4-byte inventory item slots: with countOnly == 0 it returns the index of the first empty
 * slot (or -1 when the inventory is full); otherwise it counts every empty slot and returns that
 * count.
 */
u32 getEmptyItemSlot(u32 countOnly) {
    u32 slotNo;
    u32 emptyCount;
    s32 offset;
    u32 result;
    u8 *pSlotCount;

    slotNo = 0;
    emptyCount = 0;
    pSlotCount = &gInventorySlotCount;
    offset = 0;
    while (1) {
        if (*(Inventory + offset) == 0) {
            emptyCount += 1;
            if (countOnly == 0) {
                return slotNo;
            }
        }
        offset += 4;
        slotNo += 1;
        if (slotNo >= *pSlotCount) {
            result = -1U;
            if (countOnly != 0) {
                result = emptyCount;
            }
            return result;
        }
    }
}
