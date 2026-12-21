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
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 (*padIsEngaged)(void *);
extern M2C_UNK padCallbackA;
extern M2C_UNK padCallbackB;

/**
 * Initializes a pad slot when the controller check passes: sets the enabled
 * flag at offset 0x46, stores two callback pointers at 0x14 and 0x18, records
 * the user value at 0x20, and returns 1; returns 0 if the pad is not engaged.
 */
s32 padInitPad(void *arg0, s32 arg1) {

    if (padIsEngaged(arg0) == 0) {
        M2C_FIELD(arg0, s8 *, 0x46) = 1;
        M2C_FIELD(arg0, M2C_UNK **, 0x14) = &padCallbackA;
        M2C_FIELD(arg0, s32 *, 0x20) = arg1;
        M2C_FIELD(arg0, M2C_UNK **, 0x18) = &padCallbackB;
        return 1;
    }
    return 0;
}
