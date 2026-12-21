s32 checkBitFlag(s32 arg0, u32 arg1);
void setItemSlotCount(u32 no, u32 num);
extern u8 gItemHaveFlags[];
extern u8 gItemSlotData[];
extern u8 gEquipItemNo;
extern u8 gItemCounter;
extern u16 gItemUseCount[];

/**
 * Checks whether an item can be used and decrements its equipped-slot count.
 * Returns 1 when usable, 0 otherwise. The have-flag and a 0xFF sentinel count
 * mean always usable; handgun (0xF) and herb (0x12) share a use counter that
 * resets after 8 uses, while the knife (0x10) uses the same counter.
 */
s32 checkItemUsable(u32 itemId, s32 count)
{
    u32 equipItemNo;
    u32 slotCount;

    equipItemNo = gEquipItemNo;
    slotCount = *(gItemSlotData + (equipItemNo * 4));
    if (checkBitFlag((s32)&gItemHaveFlags, itemId) != 0) {
        return 1;
    }
    if (slotCount == 0xFF) {
        return 1;
    }
    if ((itemId == 0xF) || (itemId == 0x12)) {
        (*(u16 *)((u8 *)&gItemCounter + 4))++;
        if ((s16)(*(u16 *)((u8 *)&gItemCounter + 4)) < 8) {
            return 1;
        }
        *(u16 *)((u8 *)&gItemCounter + 4) = 0;
        if (slotCount == 0) {
            return 0;
        }
        slotCount--;
        setItemSlotCount(equipItemNo, slotCount);
    }
    if (itemId == 0x10) {
        u16 *useCount = gItemUseCount;
        u16 nextCount = *useCount + 1;
        *useCount = nextCount;
        if ((s16)nextCount < 8) {
            return 1;
        }
        *useCount = 0;
        if (slotCount == 0) {
            return 0;
        }
        slotCount--;
        setItemSlotCount(equipItemNo, slotCount);
    }
    if (itemId == 0xE) {
        if (count != 0) {
            slotCount -= 2;
        } else {
            slotCount--;
        }
        setItemSlotCount(equipItemNo, slotCount);
        return 1;
    }
    if (slotCount != 0) {
        setItemSlotCount(equipItemNo, slotCount - 1);
        return 1;
    }
    return 0;
}
