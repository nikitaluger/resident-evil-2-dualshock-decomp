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

s32 findItemSlotById(u8);                              /* extern */

/**
 * SCE script opcode handler that tests the player inventory: it reads an item id from the script
 * record, advances the script pointer by 2 and returns 1 when the item is carried, 0 when it is not
 * (which makes the dispatcher unwind the task).
 */
u32 sceExecCheckItem(void *pTask) {
    void *pScript;
    u8 itemId;

    pScript = M2C_FIELD(pTask, M2C_UNK **, 0x1C);
    itemId = M2C_FIELD(pScript, u8 *, 1);
    M2C_FIELD(pTask, M2C_UNK **, 0x1C) = (void *) (pScript + 2);
    return (u32) ~findItemSlotById(itemId) >> 0x1F;
}


