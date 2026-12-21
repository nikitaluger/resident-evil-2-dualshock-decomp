/* identical to invAddItem in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK setInventoryItem(u32, s32, M2C_UNK, M2C_UNK);  /* extern */
u32 findInventorySlot(M2C_UNK);                         /* extern */
M2C_UNK shiftInventoryItems(M2C_UNK);                     /* extern */
M2C_UNK loadStatusItemIcon(s32, s32);                    /* extern */

/**
 * Adds an item to the inventory, handling weapon-pair items specially by shifting slots and creating
 * two linked entries, otherwise inserting into the first free slot and loading its status icon.
 */
void invAddItem(s32 itemId, M2C_UNK count, s32 iconBase) {
    s32 iconSlot;
    s32 iconId;
    u32 slot;

    slot = findInventorySlot(0);
    if (itemId != 0x13) {
        if ((u32) (itemId - 0xE) < 6U) {
            shiftInventoryItems(1);
            setInventoryItem(0U, itemId, count, 1);
            loadStatusItemIcon(0, iconBase);
            setInventoryItem(1U, itemId, count, 2);
            iconSlot = 1;
            iconId = iconBase + 0x4B0;
        } else {
            goto block_4;
        }
    } else {
block_4:
        setInventoryItem(slot, itemId, count, 0);
        iconSlot = slot >> 1;
        iconSlot += slot;
        iconId = iconBase;
    }
    loadStatusItemIcon(iconSlot, iconId);
}


