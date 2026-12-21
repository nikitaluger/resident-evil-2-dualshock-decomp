#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 findItemSlotById();
s32 compactInventoryItems();
extern char g_itemIdBySlot[];
extern char gItemSlotData[];
extern char g_itemCursorBySlot[];

/**
 * Removes items from the inventory: advances the actor's item-entry pointer by
 * three entries, looks up the entry's item id in the inventory, subtracts the
 * entry's quantity from that slot's count, clears the slot (and compacts the
 * inventory) when the count reaches zero, and always returns 1.
 */
s32 removeItemFromInventory(void *itemWork) {
    void *itemEntry;
    s32 slot;
    s32 slotOffset;
    s8 newCount;

    itemEntry = M2C_FIELD(itemWork, s32 **, 0x1C);
    M2C_FIELD(itemWork, s32 **, 0x1C) = (void *) (itemEntry + 3);
    slot = findItemSlotById(M2C_FIELD(itemEntry, u8 *, 1));
    slotOffset = slot * 4;
    if (slot >= 0) {
        newCount = *(gItemSlotData + slotOffset) - M2C_FIELD(itemEntry, u8 *, 2);
        *(gItemSlotData + slotOffset) = newCount;
        if (!(newCount & 0xFF)) {
            *(g_itemIdBySlot + slotOffset) = 0;
            *(gItemSlotData + slotOffset) = 0;
            *(g_itemCursorBySlot + slotOffset) = 0;
        }
        compactInventoryItems(slotOffset);
    }
    return 1;
}
