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

M2C_UNK setItemWork(u32, s32, M2C_UNK, M2C_UNK);  /* extern */
u32 getEmptyItemSlot(M2C_UNK);                         /* extern */
M2C_UNK shiftItemWork(M2C_UNK);                     /* extern */
M2C_UNK statusLoadItemIcon(s32, s32);                    /* extern */

/**
 * Adds an item to the inventory and loads its status-screen icon. Two-slot weapons (IDs 0x0E-0x12) are
 * shifted to the front as a paired entry with two icon halves; all other items use the first empty
 * slot.
 */
void addInventoryItem(s32 itemId, M2C_UNK itemNum, s32 iconData) {
    s32 iconSlot;
    s32 iconSrc;
    u32 slot;

    slot = getEmptyItemSlot(0);
    if (itemId != 0x13) {
        if ((u32) (itemId - 0xE) < 6U) {
            shiftItemWork(1);
            setItemWork(0U, itemId, itemNum, 1);
            statusLoadItemIcon(0, iconData);
            setItemWork(1U, itemId, itemNum, 2);
            iconSlot = 1;
            iconSrc = iconData + 0x4B0;
        } else {
            goto block_4;
        }
    } else {
block_4:
        setItemWork(slot, itemId, itemNum, 0);
        iconSlot = slot >> 1;
        iconSlot += slot;
        iconSrc = iconData;
    }
    statusLoadItemIcon(iconSlot, iconSrc);
}


