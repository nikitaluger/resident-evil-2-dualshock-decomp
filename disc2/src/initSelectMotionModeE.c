/* identical to initSelectMotionModeE in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Initializes select-screen motion/work fields for motion type 0xE, setting fixed view/aim values on
 * the work object and its parts sub-structure.
 */
void initSelectMotionModeE(void *work) {
    void *parts;

    M2C_FIELD(work, s16 *, 0x98) = -0x546;
    parts = M2C_FIELD(work, M2C_UNK **, 0x198);
    M2C_FIELD(work, s16 *, 0x9A) = 0x15E;
    M2C_FIELD(work, s16 *, 0x9E) = 0x546;
    M2C_FIELD(work, s16 *, 0x9C) = 0x15E;
    M2C_FIELD(work, s16 *, 0x90) = 0x15E;
    M2C_FIELD(work, s16 *, 0x92) = 0x15E;
    M2C_FIELD(parts, s32 *, 0xA88) = (s32) (parts + 0x48);
    M2C_FIELD(parts, s32 *, 0xA40) = 0x42;
    M2C_FIELD(parts, s32 *, 0xA14) = 0;
    M2C_FIELD(parts, M2C_UNK **, 0xAA8) = parts;
    M2C_FIELD(parts, s32 *, 0xA44) = -0x28E;
    M2C_FIELD(parts, s32 *, 0xA48) = 0;
    M2C_FIELD(parts, s16 *, 0xA7C) = 0;
    M2C_FIELD(parts, s16 *, 0xA7E) = 0;
    M2C_FIELD(parts, s16 *, 0xA80) = 0;
    M2C_FIELD(parts, s16 *, 0xAAC) = 0;
    M2C_FIELD(parts, s16 *, 0xAAE) = 0;
}
