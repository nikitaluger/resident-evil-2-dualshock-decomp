/* identical to func_80057DE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80057DA8 (matched), with its names changed by decompdecomp */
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

extern u32 gKeyTrigger;

/**
 * Checks a key-trigger mask from the SCE command stream and returns the expected value (or its
 * inverse) based on whether the key is pressed.
 */
s32 sceCheckKeyTrigger(void *pTask) {
    u8 *data;
    u32 expected;
    u32 result;
    u32 mask;

    data = M2C_FIELD(pTask, u8 **, 0x1C);
    expected = data[1];
    mask = M2C_FIELD(data, u16 *, 2);
    M2C_FIELD(pTask, u8 **, 0x1C) = data + 4;
    if ((gKeyTrigger & mask) != 0) {
        result = expected;
    } else {
        result = expected ^ 1;
    }
    return result;
}
