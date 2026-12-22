/* identical to func_80055A84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Reads a speed slot index and 16-bit value from the script, advances the script pointer, and stores
 * the value into the task's speed table.
 */
s32 sceSetSpeedValue(void *task) {
    u8 speedIndex;
    u16 speedValue;
    u8 *script;

    script = M2C_FIELD(task, u8 **, 0x1C);
    speedIndex = script[1];
    speedValue = M2C_FIELD(script, u16 *, 2);
    M2C_FIELD(task, u8 **, 0x1C) = script + 4;
    M2C_FIELD((s8 *) task + (speedIndex * 2), s16 *, 0x158) = (s16) speedValue;
    return 1;
}
