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

M2C_UNK RotMatrix(s32, void *);                 /* extern */

/**
 * Zeros the actor's rotation angles (X/Y/Z at work+0x13C/0x13E/0x140) then
 * builds its rotation matrix at work+0x11C via RotMatrix. Table-dispatched.
 */
void setActorRotationMatrix(void *work) {
    M2C_FIELD(work, s16 *, 0x13C) = 0;
    M2C_FIELD(work, s16 *, 0x13E) = 0;
    M2C_FIELD(work, s16 *, 0x140) = 0;
    RotMatrix((s32)(work + 0x13C), work + 0x11C);
}
