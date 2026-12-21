typedef struct {
    unsigned char Id;
    unsigned char Num;
    unsigned char Size;
    unsigned char pad;
} ITEM_WORK;

extern ITEM_WORK Inventory[];
extern unsigned char gInventorySlotCount[];

/**
 * Searches the player inventory for the first slot holding itemId and returns its slot index, or -1
 * when the item is not carried. gInventorySlotCount[0] bounds the scan.
 */
int findItemSlotById(unsigned int itemId) {
    unsigned int slotIndex;

    slotIndex = 0;
    do {
        if (Inventory[slotIndex].Id == itemId) {
            return (int) slotIndex;
        }
        slotIndex++;
    } while (slotIndex < gInventorySlotCount[0]);
    return -1;
}
