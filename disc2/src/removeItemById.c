/* identical to func_800585E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

/* Removes an inventory item by ID: finds the slot holding the item id stored at pObject->data[1], clears that slot's id/data/cursor records, compacts the inventory, and advances the data pointer by two bytes. */ s32 removeItemById(void *pObject) {
    s32 slotIndex;
    s32 unused;

    slotIndex = findItemSlotById(M2C_FIELD(M2C_FIELD(pObject, s32 **, 0x1C), u8 *, 1));
    if (slotIndex >= 0) {
        *(g_itemIdBySlot + slotIndex * 4) = 0;
        *(gItemSlotData + slotIndex * 4) = 0;
        *(g_itemCursorBySlot + slotIndex * 4) = 0;
    }
    compactInventoryItems();
    M2C_FIELD(pObject, s32 **, 0x1C) = (void *) ((s8 *) M2C_FIELD(pObject, s32 **, 0x1C) + 2);
    return 1;
}


