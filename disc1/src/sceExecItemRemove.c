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
s32 removeInventoryItem();
extern char Inventory[];
extern char gItemWork[];
extern char gItemSlotSize[];

/**
 * Handles the 2-byte "remove item" scene command: the byte after the opcode is
 * an item id, so it finds that item's inventory slot, clears the slot's
 * Id/Num/Size fields, compacts the inventory and advances the script cursor
 * past the command. Always returns 1 (command handled).
 */
s32 sceExecItemRemove(SceCmdStream *pCmd) {
    s32 slot;

    slot = findItemSlotById(pCmd->Data[1]);
    if (slot >= 0) {
        Inventory[slot * 4] = 0;
        gItemWork[slot * 4] = 0;
        gItemSlotSize[slot * 4] = 0;
    }
    removeInventoryItem();
    pCmd->Data += 2;
    return 1;
}
