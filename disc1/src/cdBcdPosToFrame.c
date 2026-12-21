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

/* Converts a 3-byte packed BCD CD position (minutes:seconds:frames at 75 fps) to an absolute frame count, minus a 150-frame lead-in offset. Used by cdIntToBcdPos callers. */ s32 cdBcdPosToFrame(void *bcdPos) {
    u8 framesBcd;
    u8 secondsBcd;
    u8 minutesBcd;

    minutesBcd = M2C_FIELD(bcdPos, u8 *, 0);
    secondsBcd = M2C_FIELD(bcdPos, u8 *, 1);
    framesBcd = M2C_FIELD(bcdPos, u8 *, 2);
    return (((((((minutesBcd >> 4) * 0xA) + (minutesBcd & 0xF)) * 0x3C) + (((secondsBcd >> 4) * 0xA) + (secondsBcd & 0xF))) * 0x4B) + (((framesBcd >> 4) * 0xA) + (framesBcd & 0xF))) - 0x96;
}
