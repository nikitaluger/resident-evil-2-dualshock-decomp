/* identical to func_8008CD90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s16 gSinTable[];
extern s16 gCosTableQ2[];
extern s16 gCosTableQ4[];

/**
 * Returns the Q12 fixed-point cosine of an angle (0..0x1000 wraps to a full turn).
 * Takes the absolute angle, masks to 12 bits, then looks up one of four quadrants
 * of the shared sine table (flipped or negated as needed).
 */
s32 cosQ12(s32 angle) {
    s32 a = angle;

    if (a < 0) {
        a = -a;
    }
    a &= 0xFFF;
    if (a < 0x801) {
        if (a < 0x401) {
            return gSinTable[0x400 - a];
        }
        return -gCosTableQ2[a];
    }
    if (a < 0xC01) {
        return -gSinTable[0xC00 - a];
    }
    return gCosTableQ4[a];
}
