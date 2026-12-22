/* identical to func_8008C040 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Converts a BCD-encoded CD minute:second:frame position to a sector number (LBA), subtracting the
 * 150-frame lead-in.
 */
s32 cdBcdPosToSector(void *pos) {
    u8 frameBcd;
    u8 secondBcd;
    u8 minuteBcd;

    minuteBcd = M2C_FIELD(pos, u8 *, 0);
    secondBcd = M2C_FIELD(pos, u8 *, 1);
    frameBcd = M2C_FIELD(pos, u8 *, 2);
    return (((((((minuteBcd >> 4) * 0xA) + (minuteBcd & 0xF)) * 0x3C) + (((secondBcd >> 4) * 0xA) + (secondBcd & 0xF))) * 0x4B) + (((frameBcd >> 4) * 0xA) + (frameBcd & 0xF))) - 0x96;
}
