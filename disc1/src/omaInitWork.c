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
 * Initializes an object-model (Oma) work record: derives a facing angle from Cdir_y rotated 180
 * degrees into +0x1E4, zeroes several motion fields, sets flag bits 0x4A at +0x14C, a grey 0x404040
 * colour at +0x1BC and 0x8000 at +0x1EC.
 */
void omaInitWork(void *pOm) {
    M2C_FIELD(pOm, u16 *, 0x1EC) = 0x8000;
    M2C_FIELD(pOm, s16 *, 0x1E6) = -0xA;
    M2C_FIELD(pOm, s32 *, 0x14C) = (s32) (M2C_FIELD(pOm, s32 *, 0x14C) | 0x4A);
    M2C_FIELD(pOm, s32 *, 0x1BC) = 0x404040;
    M2C_FIELD(pOm, s16 *, 0x1E8) = 0;
    M2C_FIELD(pOm, s16 *, 0x1EA) = 0;
    M2C_FIELD(pOm, s16 *, 0x1F0) = 0;
    M2C_FIELD(pOm, s16 *, 0x1E4) = (s16) (M2C_FIELD(pOm, u16 *, 0x76) + 0x800);
}
