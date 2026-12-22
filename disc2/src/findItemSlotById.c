/* identical to findItemSlotById in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Id;
    unsigned char Num;
    unsigned char Size;
    unsigned char pad;
} ITEM_WORK;

extern ITEM_WORK g_itemIdBySlot[];
extern unsigned char g_maxItemSlots[];

/**
 * Returns the inventory slot index for the given item ID, or -1 if the item is not in the current
 * inventory.
 */
int findItemSlotById(unsigned int itemId) {
    unsigned int slot;

    slot = 0;
    do {
        if (g_itemIdBySlot[slot].Id == itemId) {
            return (int) slot;
        }
        slot++;
    } while (slot < g_maxItemSlots[0]);
    return -1;
}
