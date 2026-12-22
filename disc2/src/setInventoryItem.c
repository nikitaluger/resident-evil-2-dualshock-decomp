/* identical to setInventoryItem in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 gGpuWork[];

/**
 * Stores an inventory item entry (id, quantity, size/flags) into the given carried-item slot in the
 * global work buffer.
 */
void setInventoryItem(u32 slot, u32 id, u32 num, u32 size) {
    u8 *work;

    work = gGpuWork;
    *(u8 *)(work + slot * 4 + 0x8854) = (u8)id;
    *(u8 *)(work + slot * 4 + 0x8855) = (u8)num;
    *(u8 *)(work + slot * 4 + 0x8856) = (u8)size;
}
